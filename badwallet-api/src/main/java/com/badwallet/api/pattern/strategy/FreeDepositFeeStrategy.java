package com.badwallet.api.pattern.strategy;

import org.springframework.stereotype.Component;

import java.math.BigDecimal;

@Component
public class FreeDepositFeeStrategy implements FeeStrategy {

    @Override
    public BigDecimal calculateFee(BigDecimal amount) {
        return BigDecimal.ZERO;
    }
}
