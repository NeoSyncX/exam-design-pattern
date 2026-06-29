package com.badwallet.api.pattern.strategy;

import org.springframework.stereotype.Component;

import java.math.BigDecimal;

@Component
public class CreditCardDepositFeeStrategy implements FeeStrategy {

    private static final BigDecimal FIXED_FEE = BigDecimal.valueOf(500);

    @Override
    public BigDecimal calculateFee(BigDecimal amount) {
        return FIXED_FEE;
    }
}
