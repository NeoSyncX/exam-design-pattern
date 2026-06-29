package com.badwallet.api.pattern.proxy;

import java.time.LocalDate;
import java.util.List;

public interface PaymentClient {
    List<Object> getCurrentUnpaidFactures(String walletCode, String unite);
    List<Object> getFacturesByPeriod(String walletCode, LocalDate debut, LocalDate fin, String serviceName);
    void markFacturesAsPaid(List<String> references);
    void seedFactures(String walletCode, int numFactures);
}
