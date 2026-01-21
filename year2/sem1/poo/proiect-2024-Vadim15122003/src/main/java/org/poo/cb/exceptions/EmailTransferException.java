package org.poo.cb.exceptions;

public class EmailTransferException extends EmailException {
    public EmailTransferException(String email) {
        super(email);
    }

    @Override
    public String getMessage() {
        return "You are not allowed to transfer money to " + getEmail();
    }
}
