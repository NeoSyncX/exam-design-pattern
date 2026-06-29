package com.badwallet.api;

import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;
import org.springframework.data.jpa.repository.config.EnableJpaRepositories;

@SpringBootApplication
@EnableJpaRepositories(basePackages = "com.badwallet.api.repository")
public class BadWalletApiApplication {

    public static void main(String[] args) {
        SpringApplication.run(BadWalletApiApplication.class, args);
    }
}
