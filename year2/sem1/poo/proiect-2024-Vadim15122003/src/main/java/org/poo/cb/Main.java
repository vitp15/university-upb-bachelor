package org.poo.cb;

import org.poo.cb.bank.EBanca;
import org.poo.cb.bank.commands.CommandExecuter;
import org.poo.cb.bank.commands.CommandFactory;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;

public class Main {
    private static final String RESOURCES = "src/main/resources/";

    public static void main(String[] args) {
        if (args == null) {
            System.out.println("Running Main");
        } else if (args.length == 3) {
            EBanca eBanca = EBanca.getInstance();
            eBanca.clear();
            eBanca.loadCurrencyData(RESOURCES + args[0]);
            eBanca.loadActionData(RESOURCES + args[1]);
            try {
                BufferedReader bufferedReader = new BufferedReader(new FileReader(RESOURCES + args[2]));
                String line;
                CommandExecuter commandExecuter = new CommandExecuter();
                CommandFactory commandFactory = new CommandFactory();
                while ((line = bufferedReader.readLine()) != null) {
                    commandExecuter.addCommand(commandFactory.getCommand(line));
                }
                commandExecuter.executeAll();
            } catch (IOException e) {
                System.out.println(e.getMessage());
            }
        }
    }
}
