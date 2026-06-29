package com.badwallet.api.pattern.strategy;

import org.springframework.stereotype.Component;

import java.math.BigDecimal;

@Component
public class WithdrawalFeeStrategy implements FeeStrategy {

    private static final BigDecimal FEE_PERCENTAGE = BigDecimal.valueOf(0.01);
    private static final BigDecimal MAX_FEE = BigDecimal.valueOf(5000);

    @Override
    public BigDecimal calculateFee(BigDecimal amount) {
        BigDecimal fee = amount.multiply(FEE_PERCENTAGE);
        return fee.min(MAX_FEE);
    }
}
