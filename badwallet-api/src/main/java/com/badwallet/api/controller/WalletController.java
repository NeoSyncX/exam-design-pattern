package com.badwallet.api.controller;

import com.badwallet.api.dto.request.*;
import com.badwallet.api.dto.response.*;
import com.badwallet.api.service.WalletService;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springframework.data.domain.Page;
import org.springframework.data.domain.Pageable;
import org.springframework.format.annotation.DateTimeFormat;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDate;
import java.util.List;

@RestController
@RequestMapping("/api/wallets")
@RequiredArgsConstructor
public class WalletController {

    private final WalletService walletService;

    @GetMapping("/seed")
    public ResponseEntity<String> seedDatabase(
            @RequestParam(defaultValue = "10") int numWallets,
            @RequestParam(defaultValue = "100") int eventsPerWallet) {
        walletService.seedDatabase(numWallets, eventsPerWallet);
        return ResponseEntity.ok("Database seeded successfully with " + numWallets + " wallets and " + eventsPerWallet + " events per wallet");
    }

    @PostMapping
    public ResponseEntity<WalletResponse> createWallet(@Valid @RequestBody CreateWalletRequest request) {
        WalletResponse response = walletService.createWallet(request);
        return ResponseEntity.ok(response);
    }

    @GetMapping
    public ResponseEntity<Page<WalletResponse>> listWallets(
            @RequestParam(defaultValue = "0") int page,
            @RequestParam(defaultValue = "10") int size) {
        Pageable pageable = Pageable.ofSize(size).withPage(page);
        Page<WalletResponse> response = walletService.listWallets(pageable);
        return ResponseEntity.ok(response);
    }

    @GetMapping("/{phoneNumber}")
    public ResponseEntity<WalletResponse> getWalletByPhone(@PathVariable String phoneNumber) {
        WalletResponse response = walletService.getWalletByPhone(phoneNumber);
        return ResponseEntity.ok(response);
    }

    @GetMapping("/{phoneNumber}/balance")
    public ResponseEntity<BalanceResponse> getBalance(@PathVariable String phoneNumber) {
        BalanceResponse response = walletService.getBalance(phoneNumber);
        return ResponseEntity.ok(response);
    }

    @PostMapping("/{id}/deposit")
    public ResponseEntity<TransactionResultResponse> deposit(
            @PathVariable Long id,
            @Valid @RequestBody DepositRequest request) {
        TransactionResultResponse response = walletService.deposit(id, request.getAmount(), request.getPaymentMethod());
        return ResponseEntity.ok(response);
    }

    @PostMapping("/withdraw")
    public ResponseEntity<TransactionResultResponse> withdraw(@Valid @RequestBody WithdrawRequest request) {
        TransactionResultResponse response = walletService.withdraw(request.getPhoneNumber(), request.getAmount());
        return ResponseEntity.ok(response);
    }

    @PostMapping("/transfer")
    public ResponseEntity<TransactionResultResponse> transfer(@Valid @RequestBody TransferRequest request) {
        TransactionResultResponse response = walletService.transfer(
                request.getSenderPhone(),
                request.getReceiverPhone(),
                request.getAmount()
        );
        return ResponseEntity.ok(response);
    }

    @PostMapping("/pay")
    public ResponseEntity<TransactionResultResponse> payBill(@Valid @RequestBody PayBillRequest request) {
        TransactionResultResponse response = walletService.payBill(
                request.getPhoneNumber(),
                request.getServiceName(),
                request.getAmount()
        );
        return ResponseEntity.ok(response);
    }

    @PostMapping("/pay-factures")
    public ResponseEntity<TransactionResultResponse> payFactures(@Valid @RequestBody PayFacturesRequest request) {
        TransactionResultResponse response = walletService.payFactures(
                request.getPhoneNumber(),
                request.getServiceName(),
                request.getFactureReferences()
        );
        return ResponseEntity.ok(response);
    }

    @GetMapping("/{phoneNumber}/transactions")
    public ResponseEntity<List<TransactionResponse>> getTransactions(@PathVariable String phoneNumber) {
        List<TransactionResponse> response = walletService.getTransactions(phoneNumber);
        return ResponseEntity.ok(response);
    }
}
