package com.badwallet.payment.controller;

import com.badwallet.payment.dto.request.MarkPaidRequest;
import com.badwallet.payment.dto.request.SeedRequest;
import com.badwallet.payment.dto.response.FactureResponse;
import com.badwallet.payment.service.FactureService;
import lombok.RequiredArgsConstructor;
import org.springframework.format.annotation.DateTimeFormat;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDate;
import java.util.List;

@RestController
@RequestMapping("/api/factures")
@RequiredArgsConstructor
public class FactureController {

    private final FactureService factureService;

    @PostMapping("/seed")
    public ResponseEntity<String> seedFactures(@RequestBody SeedRequest request) {
        factureService.seedFactures(request);
        return ResponseEntity.ok("Factures seeded successfully for wallet: " + request.getWalletCode());
    }

    @GetMapping("/{walletCode}/current")
    public ResponseEntity<List<FactureResponse>> getCurrentUnpaidFactures(
            @PathVariable String walletCode,
            @RequestParam(required = false) String unite) {
        
        if (unite != null && !unite.isEmpty()) {
            return ResponseEntity.ok(factureService.getUnpaidFacturesByWalletAndUnite(walletCode, unite));
        }
        return ResponseEntity.ok(factureService.getUnpaidFacturesByWallet(walletCode));
    }

    @GetMapping("/{walletCode}/periode")
    public ResponseEntity<List<FactureResponse>> getFacturesByPeriod(
            @PathVariable String walletCode,
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate debut,
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate fin,
            @RequestParam(required = false) String serviceName) {
        
        if (serviceName != null && !serviceName.isEmpty()) {
            return ResponseEntity.ok(factureService.getFacturesByServiceAndDateRange(walletCode, serviceName, debut, fin));
        }
        return ResponseEntity.ok(factureService.getFacturesByDateRange(walletCode, debut, fin));
    }

    @PostMapping("/mark-paid")
    public ResponseEntity<String> markFacturesAsPaid(@RequestBody MarkPaidRequest request) {
        factureService.markFacturesAsPaid(request.getReferences());
        return ResponseEntity.ok("Factures marked as paid successfully");
    }
}
