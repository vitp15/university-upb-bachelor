package org.poo.cb.bank.commands;

import org.poo.cb.bank.EBanca;
import org.poo.cb.exceptions.MyException;

import java.util.LinkedList;

public class CommandExecuter {
    private final LinkedList<Command> commands;

    public CommandExecuter() {
        commands = new LinkedList<>();
    }

    public void addCommand(Command command) {
        commands.addLast(command);
    }

    public void executeAll() {
        for (Command command : commands) {
            try {
                if (command != null) {
                    command.execute(EBanca.getInstance());
                }
            } catch (MyException e) {
                System.out.println(e.getMessage());
            }
        }
        commands.clear();
    }
}
