package org.poo.cb.bank;

import com.opencsv.CSVReader;
import com.opencsv.CSVReaderBuilder;
import com.opencsv.exceptions.CsvValidationException;
import org.poo.cb.bank.utils.Action;
import org.poo.cb.bank.utils.MyCurrency;
import org.poo.cb.bank.utils.strategies.Context;
import org.poo.cb.bank.utils.strategies.SMASrategy;
import org.poo.cb.bank.utils.users.CommonUser;
import org.poo.cb.bank.utils.users.PremiumUser;
import org.poo.cb.bank.utils.users.User;
import org.poo.cb.exceptions.AccountException;
import org.poo.cb.exceptions.EmailException;
import org.poo.cb.exceptions.EmailTransferException;
import org.poo.cb.exceptions.MyException;

import java.io.FileReader;
import java.io.IOException;
import java.util.ArrayList;
import java.util.HashMap;

public class EBanca {
    private final static EBanca eBanca = new EBanca();
    private final HashMap<String, MyCurrency> currencies;
    private final HashMap<String, User> users;
    private final HashMap<String, Action> actions;

    private EBanca() {
        currencies = new HashMap<>();
        users = new HashMap<>();
        actions = new HashMap<>();
    }

    public static EBanca getInstance() {
        return eBanca;
    }

    public void clear() {
        currencies.clear();
        users.clear();
        actions.clear();
    }

    public void loadCurrencyData(String path) {
        try {
            CSVReader csvReader = new CSVReader(new FileReader(path));
            String[] firstLine = csvReader.readNext();
            String[] nextLine;
            while ((nextLine = csvReader.readNext()) != null) {
                MyCurrency currency = new MyCurrency(nextLine[0]);
                for (int i = 1; i < nextLine.length; i++) {
                    currency.addExchangeRate(firstLine[i], Double.parseDouble(nextLine[i]));
                }
                currencies.put(currency.getName(), currency);
            }
        } catch (CsvValidationException | IOException | NumberFormatException e) {
            System.out.println(e.getMessage());
        }
    }

    public void loadActionData(String path) {
        try {
            CSVReader csvReader = new CSVReaderBuilder(new FileReader(path)).withSkipLines(1).build();
            String[] nextLine;
            while ((nextLine = csvReader.readNext()) != null) {
                Action action = new Action(nextLine[0]);
                for (int i = 1; i < nextLine.length; i++) {
                    action.updateValue(Double.parseDouble(nextLine[i]));
                }
                actions.put(action.getName(), action);
            }
        } catch (CsvValidationException | IOException | NumberFormatException e) {
            System.out.println(e.getMessage());
        }
    }

    public void createUser(String email, String firstName, String lastName, String address) throws EmailException {
        if (users.get(email) != null) {
            throw new EmailException("already exists", email);
        }
        users.put(email, new CommonUser(email, firstName, lastName, address));
    }

    public void addFriend(String emailUser, String emailFriend) throws EmailException {
        User user = users.get(emailUser);
        User friend = users.get(emailFriend);
        if (user == null) {
            throw new EmailException("doesn't exist", emailUser);
        }
        if (friend == null) {
            throw new EmailException("doesn't exist", emailFriend);
        }
        user.addFriend(friend);
        friend.addFriend(user);
    }

    public void addAccount(String email, String currency) throws AccountException, EmailException {
        User user = users.get(email);
        MyCurrency myCurrency = currencies.get(currency);
        if (user == null) {
            throw new EmailException("doesn't exist", email);
        }
        if (myCurrency != null) {
            user.addAccount(myCurrency);
        }
    }

    public void addMoney(String email, String currency, Double amount) throws AccountException, EmailException {
        User user = users.get(email);
        if (user == null) {
            throw new EmailException("doesn't exist", email);
        }
        user.addMoney(currency, amount);
    }

    public void exchangeMoney(String email, String sourceCurrency, String destinationCurrency, Double amount) throws EmailException, AccountException {
        User user = users.get(email);
        if (user == null) {
            throw new EmailException("doesn't exist", email);
        }
        user.exchangeMoney(sourceCurrency, destinationCurrency, amount);
    }

    public void transferMoney(String email, String friendEmail, String currency, Double ammount) throws EmailException, AccountException {
        User user = users.get(email);
        if (user == null) {
            throw new EmailException("doesn't exist", email);
        }
        if (!user.isFriend(friendEmail)) {
            throw new EmailTransferException(friendEmail);
        }
        User friend = users.get(friendEmail);
        user.transfer(friend, currency, ammount);
    }

    public void buyStocks(String email, String company, Double amount) throws EmailException, AccountException {
        User user = users.get(email);
        if (user == null) {
            throw new EmailException("doesn't exist", email);
        }
        Action action = actions.get(company);
        if (action != null) {
            user.buyStocks(action, amount);
        }
    }

    public void recommendStocks() {
        Context context = new Context(new SMASrategy());
        ArrayList<Action> recommendedActions = context.getRecommendedActions(actions);
        System.out.print("{\"stocksToBuy\":[");
        for (Action action : recommendedActions) {
            System.out.print((action != recommendedActions.get(0) ? "," : "") + "\"" + action + "\"");
        }
        System.out.println("]}");
    }

    public void listUser(String email) throws EmailException {
        User user = users.get(email);
        if (user == null) {
            throw new EmailException("doesn't exist", email);
        }
        System.out.println(user.details());
    }

    public void listPortfolio(String email) throws EmailException {
        User user = users.get(email);
        if (user == null) {
            throw new EmailException("doesn't exist", email);
        }
        System.out.println(user.getPortfolio());
    }

    public void buyPremium(String email) throws MyException {
        User user = users.get(email);
        if (user == null) {
            throw new EmailException("doesn't exist", email);
        }
        user.buyPremium();
        user = new PremiumUser(user);
        users.put(user.getEmail(), user);
    }

    public boolean isRecommended(Action action) {
        return new Context(new SMASrategy()).getRecommendedActions(actions).contains(action);
    }
}
