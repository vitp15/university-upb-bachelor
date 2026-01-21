package org.poo.cb.bank.utils;

import java.util.HashMap;

public class MyCurrency {
    private final String name;
    private final HashMap<String, Double> exchangeRates;

    public MyCurrency(String name) {
        this.name = name;
        exchangeRates = new HashMap<>();
    }

    public String getName() {
        return name;
    }

    public void addExchangeRate(String currencyName, Double exchangeRate) {
        exchangeRates.put(currencyName, exchangeRate);
    }

    public Double exchangeIn(String currencyName, Double amount) {
        Double exchangeRate = exchangeRates.get(currencyName);
        return exchangeRate != null ? exchangeRate * amount : null;
    }

    @Override
    public String toString() {
        return name;
    }
}
