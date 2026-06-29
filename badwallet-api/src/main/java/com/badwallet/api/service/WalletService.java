package com.badwallet.api.service;

import com.badwallet.api.dto.request.*;
import com.badwallet.api.dto.response.*;
import com.badwallet.api.entity.Transaction;
import com.badwallet.api.entity.Wallet;
import com.badwallet.api.pattern.proxy.PaymentClient;
import com.badwallet.api.pattern.strategy.CreditCardDepositFeeStrategy;
import com.badwallet.api.pattern.strategy.FeeStrategy;
import com.badwallet.api.pattern.strategy.FreeDepositFeeStrategy;
import com.badwallet.api.pattern.strategy.WithdrawalFeeStrategy;
import com.badwallet.api.repository.TransactionRepository;
import com.badwallet.api.repository.WalletRepository;
import lombok.RequiredArgsConstructor;
import org.springframework.data.domain.Page;
import org.springframework.data.domain.Pageable;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;
import java.util.stream.Collectors;

@Service
@RequiredArgsConstructor
public class WalletService {

    private final WalletRepository walletRepository;
    private final TransactionRepository transactionRepository;
    private final PaymentClient paymentClient;
    private final WithdrawalFeeStrategy withdrawalFeeStrategy;
    private final CreditCardDepositFeeStrategy creditCardDepositFeeStrategy;
    private final FreeDepositFeeStrategy freeDepositFeeStrategy;

    @Transactional
    public void seedDatabase(int numWallets, int eventsPerWallet) {
        try {
            for (int i = 1; i <= numWallets; i++) {
                String walletCode = String.format("WLT-%07d", i);
                String phoneNumber = String.format("+221770000%03d", i);
                
                Wallet wallet = new Wallet();
                wallet.setCode(walletCode);
                wallet.setPhoneNumber(phoneNumber);
                wallet.setEmail("client" + i + "@badwallet.com");
                wallet.setBalance(BigDecimal.valueOf(100000));
                wallet.setCurrency("XOF");
                wallet.setCreatedAt(LocalDateTime.now());
                wallet.setUpdatedAt(LocalDateTime.now());
                
                wallet = walletRepository.save(wallet);
                
                try {
                    paymentClient.seedFactures(walletCode, eventsPerWallet);
                } catch (Exception e) {
                    System.err.println("Error seeding factures for wallet " + walletCode + ": " + e.getMessage());
                }
                
                for (int j = 1; j <= eventsPerWallet; j++) {
                    try {
                        generateRandomTransaction(wallet, j);
                    } catch (Exception e) {
                        System.err.println("Error generating transaction " + j + " for wallet " + walletCode + ": " + e.getMessage());
                    }
                }
            }
        } catch (Exception e) {
            System.err.println("Error in seedDatabase: " + e.getMessage());
            e.printStackTrace();
            throw new RuntimeException("Seed failed: " + e.getMessage(), e);
        }
    }

    private void generateRandomTransaction(Wallet wallet, int eventNum) {
        int transactionType = eventNum % 4;
        BigDecimal amount = BigDecimal.valueOf(1000 + Math.random() * 5000);
        
        switch (transactionType) {
            case 0 -> deposit(wallet.getId(), amount, "WALLET_TARGET");
            case 1 -> withdraw(wallet.getPhoneNumber(), amount);
            case 2 -> {
                String receiverPhone = String.format("+221770000%03d", (wallet.getId() % 10) + 1);
                if (!receiverPhone.equals(wallet.getPhoneNumber())) {
                    transfer(wallet.getPhoneNumber(), receiverPhone, amount);
                }
            }
            case 3 -> payBill(wallet.getPhoneNumber(), "ISM", amount);
        }
    }

    @Transactional
    public WalletResponse createWallet(CreateWalletRequest request) {
        Wallet wallet = new Wallet();
        wallet.setCode(request.getCode());
        wallet.setPhoneNumber(request.getPhoneNumber());
        wallet.setEmail(request.getEmail());
        wallet.setBalance(request.getInitialBalance());
        wallet.setCurrency(request.getCurrency());
        wallet.setCreatedAt(LocalDateTime.now());
        wallet.setUpdatedAt(LocalDateTime.now());
        
        wallet = walletRepository.save(wallet);
        
        return toWalletResponse(wallet);
    }

    public Page<WalletResponse> listWallets(Pageable pageable) {
        return walletRepository.findAll(pageable).map(this::toWalletResponse);
    }

    public WalletResponse getWalletByPhone(String phoneNumber) {
        Wallet wallet = walletRepository.findByPhoneNumber(phoneNumber)
                .orElseThrow(() -> new RuntimeException("Wallet not found"));
        return toWalletResponse(wallet);
    }

    public BalanceResponse getBalance(String phoneNumber) {
        Wallet wallet = walletRepository.findByPhoneNumber(phoneNumber)
                .orElseThrow(() -> new RuntimeException("Wallet not found"));
        return new BalanceResponse(wallet.getPhoneNumber(), wallet.getBalance(), wallet.getCurrency());
    }

    @Transactional
    public TransactionResultResponse deposit(Long walletId, BigDecimal amount, String paymentMethod) {
        Wallet wallet = walletRepository.findById(walletId)
                .orElseThrow(() -> new RuntimeException("Wallet not found"));
        
        FeeStrategy feeStrategy = paymentMethod.equals("CREDIT_CARD") 
                ? creditCardDepositFeeStrategy 
                : freeDepositFeeStrategy;
        BigDecimal fee = feeStrategy.calculateFee(amount);
        BigDecimal newBalance = wallet.getBalance().add(amount).subtract(fee);
        
        wallet.setBalance(newBalance);
        wallet.setUpdatedAt(LocalDateTime.now());
        walletRepository.save(wallet);
        
        createTransaction(wallet, "DEPOSIT", amount, fee, newBalance, "Deposit via " + paymentMethod, paymentMethod, null);
        
        return new TransactionResultResponse("Deposit successful", newBalance, fee);
    }

    @Transactional
    public TransactionResultResponse withdraw(String phoneNumber, BigDecimal amount) {
        Wallet wallet = walletRepository.findByPhoneNumber(phoneNumber)
                .orElseThrow(() -> new RuntimeException("Wallet not found"));
        
        BigDecimal fee = withdrawalFeeStrategy.calculateFee(amount);
        BigDecimal totalAmount = amount.add(fee);
        
        if (wallet.getBalance().compareTo(totalAmount) < 0) {
            throw new RuntimeException("Insufficient balance");
        }
        
        BigDecimal newBalance = wallet.getBalance().subtract(totalAmount);
        wallet.setBalance(newBalance);
        wallet.setUpdatedAt(LocalDateTime.now());
        walletRepository.save(wallet);
        
        createTransaction(wallet, "WITHDRAWAL", amount, fee, newBalance, "Withdrawal", null, null);
        
        return new TransactionResultResponse("Withdrawal successful", newBalance, fee);
    }

    @Transactional
    public TransactionResultResponse transfer(String senderPhone, String receiverPhone, BigDecimal amount) {
        Wallet sender = walletRepository.findByPhoneNumber(senderPhone)
                .orElseThrow(() -> new RuntimeException("Sender wallet not found"));
        Wallet receiver = walletRepository.findByPhoneNumber(receiverPhone)
                .orElseThrow(() -> new RuntimeException("Receiver wallet not found"));
        
        BigDecimal fee = withdrawalFeeStrategy.calculateFee(amount);
        BigDecimal totalAmount = amount.add(fee);
        
        if (sender.getBalance().compareTo(totalAmount) < 0) {
            throw new RuntimeException("Insufficient balance");
        }
        
        BigDecimal senderNewBalance = sender.getBalance().subtract(totalAmount);
        BigDecimal receiverNewBalance = receiver.getBalance().add(amount);
        
        sender.setBalance(senderNewBalance);
        sender.setUpdatedAt(LocalDateTime.now());
        receiver.setBalance(receiverNewBalance);
        receiver.setUpdatedAt(LocalDateTime.now());
        
        walletRepository.save(sender);
        walletRepository.save(receiver);
        
        createTransaction(sender, "TRANSFER_OUT", amount, fee, senderNewBalance, "Transfer to " + receiverPhone, null, receiverPhone);
        createTransaction(receiver, "TRANSFER_IN", amount, BigDecimal.ZERO, receiverNewBalance, "Transfer from " + senderPhone, null, senderPhone);
        
        return new TransactionResultResponse("Transfer successful", senderNewBalance, fee);
    }

    @Transactional
    public TransactionResultResponse payBill(String phoneNumber, String serviceName, BigDecimal amount) {
        Wallet wallet = walletRepository.findByPhoneNumber(phoneNumber)
                .orElseThrow(() -> new RuntimeException("Wallet not found"));
        
        if (wallet.getBalance().compareTo(amount) < 0) {
            throw new RuntimeException("Insufficient balance");
        }
        
        BigDecimal newBalance = wallet.getBalance().subtract(amount);
        wallet.setBalance(newBalance);
        wallet.setUpdatedAt(LocalDateTime.now());
        walletRepository.save(wallet);
        
        createTransaction(wallet, "BILL_PAYMENT", amount, BigDecimal.ZERO, newBalance, "Payment for " + serviceName, null, null);
        
        return new TransactionResultResponse("Bill payment successful", newBalance, BigDecimal.ZERO);
    }

    @Transactional
    public TransactionResultResponse payFactures(String phoneNumber, String serviceName, List<String> factureReferences) {
        Wallet wallet = walletRepository.findByPhoneNumber(phoneNumber)
                .orElseThrow(() -> new RuntimeException("Wallet not found"));
        
        BigDecimal totalAmount = BigDecimal.ZERO;
        for (String ref : factureReferences) {
            totalAmount = totalAmount.add(BigDecimal.valueOf(5000));
        }
        
        if (wallet.getBalance().compareTo(totalAmount) < 0) {
            throw new RuntimeException("Insufficient balance");
        }
        
        BigDecimal newBalance = wallet.getBalance().subtract(totalAmount);
        wallet.setBalance(newBalance);
        wallet.setUpdatedAt(LocalDateTime.now());
        walletRepository.save(wallet);
        
        paymentClient.markFacturesAsPaid(factureReferences);
        
        createTransaction(wallet, "FACTURE_PAYMENT", totalAmount, BigDecimal.ZERO, newBalance, 
                "Payment for factures: " + String.join(", ", factureReferences), null, null);
        
        return new TransactionResultResponse("Factures paid successfully", newBalance, BigDecimal.ZERO);
    }

    public List<TransactionResponse> getTransactions(String phoneNumber) {
        return transactionRepository.findByWalletPhoneNumberOrderByCreatedAtDesc(phoneNumber).stream()
                .map(this::toTransactionResponse)
                .collect(Collectors.toList());
    }

    private void createTransaction(Wallet wallet, String type, BigDecimal amount, BigDecimal fee, 
                                   BigDecimal balanceAfter, String description, String paymentMethod, String counterpartyPhone) {
        Transaction transaction = new Transaction();
        transaction.setWallet(wallet);
        transaction.setType(type);
        transaction.setAmount(amount);
        transaction.setFee(fee);
        transaction.setBalanceAfter(balanceAfter);
        transaction.setDescription(description);
        transaction.setCreatedAt(LocalDateTime.now());
        transaction.setPaymentMethod(paymentMethod);
        transaction.setCounterpartyPhone(counterpartyPhone);
        
        transactionRepository.save(transaction);
    }

    private WalletResponse toWalletResponse(Wallet wallet) {
        return new WalletResponse(
                wallet.getId(),
                wallet.getCode(),
                wallet.getPhoneNumber(),
                wallet.getEmail(),
                wallet.getBalance(),
                wallet.getCurrency(),
                wallet.getCreatedAt(),
                wallet.getUpdatedAt()
        );
    }

    private TransactionResponse toTransactionResponse(Transaction transaction) {
        return new TransactionResponse(
                transaction.getId(),
                transaction.getType(),
                transaction.getAmount(),
                transaction.getFee(),
                transaction.getBalanceAfter(),
                transaction.getDescription(),
                transaction.getCreatedAt(),
                transaction.getPaymentMethod(),
                transaction.getCounterpartyPhone()
        );
    }
}
