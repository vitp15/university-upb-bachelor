package org.example.exceptions;

import javax.naming.InvalidNameException;

public class DublicateNameException extends InvalidNameException {
    private final String dublicatedName;

    public DublicateNameException(String dublicatedName) {
        this.dublicatedName = dublicatedName;
    }

    @Override
    public String getMessage() {
        return "***" + System.lineSeparator() + "Student duplicat: " + dublicatedName;
    }
}
