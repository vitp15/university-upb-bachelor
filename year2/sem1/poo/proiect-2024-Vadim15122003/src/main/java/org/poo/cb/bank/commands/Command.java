package org.poo.cb.bank.commands;

import org.poo.cb.bank.EBanca;
import org.poo.cb.exceptions.MyException;

public interface Command {
    void execute(EBanca eBanca) throws MyException;
}
