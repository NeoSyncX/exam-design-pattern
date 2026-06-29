package com.badwallet.api.pattern.proxy;

import lombok.RequiredArgsConstructor;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.http.HttpEntity;
import org.springframework.http.HttpMethod;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Component;
import org.springframework.web.client.RestTemplate;

import java.time.LocalDate;
import java.util.List;

@Component
@RequiredArgsConstructor
@SuppressWarnings("unchecked")
public class PaymentServiceProxy implements PaymentClient {

    private final RestTemplate restTemplate;

    @Value("${payment.service.url}")
    private String paymentServiceUrl;

    @Override
    public List<Object> getCurrentUnpaidFactures(String walletCode, String unite) {
        String url = unite != null && !unite.isEmpty()
                ? paymentServiceUrl + "/api/factures/" + walletCode + "/current?unite=" + unite
                : paymentServiceUrl + "/api/factures/" + walletCode + "/current";
        
        ResponseEntity<List> response = restTemplate.exchange(url, HttpMethod.GET, null, List.class);
        return response.getBody();
    }

    @Override
    public List<Object> getFacturesByPeriod(String walletCode, LocalDate debut, LocalDate fin, String serviceName) {
        String url = serviceName != null && !serviceName.isEmpty()
                ? paymentServiceUrl + "/api/factures/" + walletCode + "/periode?debut=" + debut + "&fin=" + fin + "&serviceName=" + serviceName
                : paymentServiceUrl + "/api/factures/" + walletCode + "/periode?debut=" + debut + "&fin=" + fin;
        
        ResponseEntity<List> response = restTemplate.exchange(url, HttpMethod.GET, null, List.class);
        return response.getBody();
    }

    @Override
    public void markFacturesAsPaid(List<String> references) {
        String url = paymentServiceUrl + "/api/factures/mark-paid";
        HttpEntity<List<String>> request = new HttpEntity<>(references);
        restTemplate.exchange(url, HttpMethod.POST, request, String.class);
    }

    @Override
    public void seedFactures(String walletCode, int numFactures) {
        String url = paymentServiceUrl + "/api/factures/seed";
        SeedRequest request = new SeedRequest(walletCode, numFactures);
        HttpEntity<SeedRequest> httpEntity = new HttpEntity<>(request);
        restTemplate.exchange(url, HttpMethod.POST, httpEntity, String.class);
    }

    private record SeedRequest(String walletCode, Integer numFactures) {}
}
