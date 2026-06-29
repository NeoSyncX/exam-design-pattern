package com.badwallet.payment.service;

import com.badwallet.payment.dto.request.MarkPaidRequest;
import com.badwallet.payment.dto.request.SeedRequest;
import com.badwallet.payment.dto.response.FactureResponse;
import com.badwallet.payment.entity.Facture;
import com.badwallet.payment.repository.FactureRepository;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.List;
import java.util.stream.Collectors;

@Service
@RequiredArgsConstructor
public class FactureService {

    private final FactureRepository factureRepository;

    public List<FactureResponse> getUnpaidFacturesByWallet(String walletCode) {
        return factureRepository.findByWalletCodeAndPaidFalse(walletCode).stream()
                .map(this::toResponse)
                .collect(Collectors.toList());
    }

    public List<FactureResponse> getUnpaidFacturesByWalletAndService(String walletCode, String serviceName) {
        return factureRepository.findByWalletCodeAndServiceNameAndPaidFalse(walletCode, serviceName).stream()
                .map(this::toResponse)
                .collect(Collectors.toList());
    }

    public List<FactureResponse> getUnpaidFacturesByWalletAndUnite(String walletCode, String unite) {
        return factureRepository.findByWalletCodeAndUniteAndPaidFalse(walletCode, unite).stream()
                .map(this::toResponse)
                .collect(Collectors.toList());
    }

    public List<FactureResponse> getFacturesByDateRange(String walletCode, LocalDate debut, LocalDate fin) {
        return factureRepository.findByWalletCodeAndDateRange(walletCode, debut, fin).stream()
                .map(this::toResponse)
                .collect(Collectors.toList());
    }

    public List<FactureResponse> getFacturesByServiceAndDateRange(String walletCode, String serviceName, LocalDate debut, LocalDate fin) {
        return factureRepository.findByWalletCodeAndServiceNameAndDateRange(walletCode, serviceName, debut, fin).stream()
                .map(this::toResponse)
                .collect(Collectors.toList());
    }

    @Transactional
    public void markFacturesAsPaid(List<String> references) {
        List<Facture> factures = factureRepository.findByReferenceIn(references);
        factures.forEach(f -> f.setPaid(true));
        factureRepository.saveAll(factures);
    }

    @Transactional
    public void seedFactures(SeedRequest request) {
        String walletCode = request.getWalletCode();
        int numFactures = request.getNumFactures();
        
        for (int i = 1; i <= numFactures; i++) {
            String serviceName = (i % 2 == 0) ? "WOYAFAL" : "ISM";
            String unite = serviceName.equals("ISM") ? "ELECTRICITE" : "EAU";
            String reference = String.format("FAC-%s-%d-%d", serviceName, getWalletNumber(walletCode), i);
            
            Facture facture = new Facture();
            facture.setWalletCode(walletCode);
            facture.setReference(reference);
            facture.setServiceName(serviceName);
            facture.setUnite(unite);
            facture.setAmount(BigDecimal.valueOf(5000 + (Math.random() * 10000)));
            facture.setDueDate(LocalDate.now().plusDays(30));
            facture.setPaid(false);
            facture.setCreatedAt(LocalDate.now());
            
            factureRepository.save(facture);
        }
    }

    private int getWalletNumber(String walletCode) {
        String numStr = walletCode.replace("WLT-", "");
        return Integer.parseInt(numStr);
    }

    private FactureResponse toResponse(Facture facture) {
        return new FactureResponse(
                facture.getId(),
                facture.getWalletCode(),
                facture.getReference(),
                facture.getServiceName(),
                facture.getUnite(),
                facture.getAmount(),
                facture.getDueDate(),
                facture.getPaid(),
                facture.getCreatedAt()
        );
    }
}
