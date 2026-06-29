package com.badwallet.api.controller;

import com.badwallet.api.pattern.proxy.PaymentClient;
import lombok.RequiredArgsConstructor;
import org.springframework.format.annotation.DateTimeFormat;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDate;
import java.util.List;

@RestController
@RequestMapping("/api/external/factures")
@RequiredArgsConstructor
public class ExternalFactureController {

    private final PaymentClient paymentClient;

    @GetMapping("/{walletCode}/current")
    public ResponseEntity<List<Object>> getCurrentUnpaidFactures(
            @PathVariable String walletCode,
            @RequestParam(required = false) String unite) {
        List<Object> response = paymentClient.getCurrentUnpaidFactures(walletCode, unite);
        return ResponseEntity.ok(response);
    }

    @GetMapping("/{walletCode}/periode")
    public ResponseEntity<List<Object>> getFacturesByPeriod(
            @PathVariable String walletCode,
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate debut,
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate fin,
            @RequestParam(required = false) String serviceName) {
        List<Object> response = paymentClient.getFacturesByPeriod(walletCode, debut, fin, serviceName);
        return ResponseEntity.ok(response);
    }
}
