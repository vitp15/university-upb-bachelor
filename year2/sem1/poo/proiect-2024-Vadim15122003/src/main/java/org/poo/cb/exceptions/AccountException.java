package org.poo.cb.exceptions;

public class AccountException extends MyException {
    private String currencyName;

    public AccountException(String message, String currencyName) {
        super(message);
        this.currencyName = currencyName;
    }

    public AccountException(String message) {
        super(message);
    }

    public String getCurrencyName() {
        return currencyName;
    }

    @Override
    public String getMessage() {
        if (currencyName != null) {
            return "Account in currency " + getCurrencyName() + " " + super.getMessage();
        } else {
            return "Account error: " + super.getMessage();
        }
    }
}
