package org.poo.cb.bank.utils;

import org.poo.cb.exceptions.InsufficientAmountException;

public class Account {
    private final MyCurrency currency;
    private Double amount;

    public Account(MyCurrency currency) {
        this.currency = currency;
        amount = 0d;
    }

    public MyCurrency getCurrency() {
        return currency;
    }

    public void addMoney(Double amount) {
        this.amount += amount;
    }

    public Double getAmount() {
        return amount;
    }

    public void takeMoney(Double amount) throws InsufficientAmountException {
        if (amount > this.amount) {
            throw new InsufficientAmountException("take", currency.getName());
        }
        this.amount -= amount;
    }

    public void transfer(Account to, Double amount, String errMessage, Double commission) throws InsufficientAmountException {
        Double toTake = to.getCurrency().exchangeIn(this.getCurrency().getName(), amount);
        toTake += toTake * commission;
        if (toTake > this.amount) {
            throw new InsufficientAmountException(errMessage, currency.getName());
        }
        takeMoney(toTake);
        to.addMoney(amount);
    }

    @Override
    public String toString() {
        return "{\"currencyName\":\"" + currency + "\"," +
                "\"amount\":\"" + String.format("%.2f", amount) + "\"}";
    }
}
