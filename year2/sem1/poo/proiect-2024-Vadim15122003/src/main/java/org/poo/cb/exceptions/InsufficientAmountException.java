package org.poo.cb.exceptions;

public class InsufficientAmountException extends AccountException {
    private final String message;

    public InsufficientAmountException(String message, String currencyName) {
        super(message, currencyName);
        this.message = message;
    }

    public InsufficientAmountException(String message) {
        super(message);
        this.message = message;
    }

    @Override
    public String getMessage() {
        return "Insufficient amount in account " + (getCurrencyName() != null ? getCurrencyName() + " for " : "for ") + message;
    }
}
