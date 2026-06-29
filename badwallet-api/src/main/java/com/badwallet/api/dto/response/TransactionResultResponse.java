package com.badwallet.api.dto.response;

import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.math.BigDecimal;

@Data
@NoArgsConstructor
@AllArgsConstructor
public class TransactionResultResponse {
    private String message;
    private BigDecimal newBalance;
    private BigDecimal fee;
}
