package com.badwallet.payment.repository;

import com.badwallet.payment.entity.Facture;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.data.repository.query.Param;
import org.springframework.stereotype.Repository;

import java.time.LocalDate;
import java.util.List;

@Repository
public interface FactureRepository extends JpaRepository<Facture, Long> {

    List<Facture> findByWalletCodeAndPaidFalse(String walletCode);

    List<Facture> findByWalletCodeAndServiceNameAndPaidFalse(String walletCode, String serviceName);

    @Query("SELECT f FROM Facture f WHERE f.walletCode = :walletCode AND f.paid = false AND f.unite = :unite")
    List<Facture> findByWalletCodeAndUniteAndPaidFalse(@Param("walletCode") String walletCode, @Param("unite") String unite);

    @Query("SELECT f FROM Facture f WHERE f.walletCode = :walletCode AND f.dueDate BETWEEN :debut AND :fin")
    List<Facture> findByWalletCodeAndDateRange(@Param("walletCode") String walletCode, @Param("debut") LocalDate debut, @Param("fin") LocalDate fin);

    @Query("SELECT f FROM Facture f WHERE f.walletCode = :walletCode AND f.serviceName = :serviceName AND f.dueDate BETWEEN :debut AND :fin")
    List<Facture> findByWalletCodeAndServiceNameAndDateRange(@Param("walletCode") String walletCode, @Param("serviceName") String serviceName, @Param("debut") LocalDate debut, @Param("fin") LocalDate fin);

    List<Facture> findByReferenceIn(List<String> references);
}
