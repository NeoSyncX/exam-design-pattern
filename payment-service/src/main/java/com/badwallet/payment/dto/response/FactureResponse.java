package com.badwallet.payment.dto.response;

import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.math.BigDecimal;
import java.time.LocalDate;

@Data
@NoArgsConstructor
@AllArgsConstructor
public class FactureResponse {
    private Long id;
    private String walletCode;
    private String reference;
    private String serviceName;
    private String unite;
    private BigDecimal amount;
    private LocalDate dueDate;
    private Boolean paid;
    private LocalDate createdAt;
}
