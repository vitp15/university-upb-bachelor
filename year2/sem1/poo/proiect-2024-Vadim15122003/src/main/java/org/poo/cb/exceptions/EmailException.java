package org.poo.cb.exceptions;

public class EmailException extends MyException {
    private final String email;
    public EmailException(String message, String email) {
        super(message);
        this.email = email;
    }

    public EmailException(String email) {
        this.email = email;
    }

    public String getEmail() {
        return email;
    }

    @Override
    public String getMessage() {
        if (super.getMessage() != null) {
            return "User with " + email + " " + super.getMessage();
        } else {
            return "Error with emali: " + email;
        }
    }
}
