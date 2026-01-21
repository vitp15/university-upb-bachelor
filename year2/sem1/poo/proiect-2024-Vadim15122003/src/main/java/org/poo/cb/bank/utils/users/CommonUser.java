package org.poo.cb.bank.utils.users;

import org.poo.cb.bank.utils.Account;
import org.poo.cb.bank.utils.Action;
import org.poo.cb.bank.utils.MyCurrency;
import org.poo.cb.bank.utils.Portfolio;
import org.poo.cb.exceptions.AccountException;
import org.poo.cb.exceptions.EmailException;
import org.poo.cb.exceptions.InsufficientAmountException;
import org.poo.cb.exceptions.MyException;

import java.util.HashMap;

public class CommonUser implements User {
    private final String email;
    private final String firstName;
    private final String lastName;
    private final String address;
    private final HashMap<String, User> friends;
    private final Portfolio portfolio;

    public CommonUser(String email, String firstName, String lastName, String address) {
        this.email = email;
        this.firstName = firstName;
        this.lastName = lastName;
        this.address = address;
        friends = new HashMap<>();
        portfolio = new Portfolio();
    }

    @Override
    public String getEmail() {
        return email;
    }

    @Override
    public String getFirstName() {
        return firstName;
    }

    @Override
    public String getLastName() {
        return lastName;
    }

    @Override
    public String getAddress() {
        return address;
    }

    @Override
    public Portfolio getPortfolio() {
        return portfolio;
    }

    @Override
    public HashMap<String, User> getFriends() {
        return friends;
    }

    @Override
    public void addFriend(User friend) throws EmailException {
        if (friends.get(friend.getEmail()) != null) {
            throw new EmailException("is already a friend", friend.getEmail());
        }
        friends.put(friend.getEmail(), friend);
    }

    @Override
    public boolean isFriend(String email) {
        return friends.get(email) != null;
    }

    @Override
    public void addAccount(MyCurrency currency) throws AccountException {
        portfolio.addAccount(currency);
    }

    @Override
    public void addMoney(String currency, Double amount) throws AccountException {
        portfolio.addMoney(currency, amount);
    }

    @Override
    public void exchangeMoney(String sourceCurrency, String destinationCurrency, Double amount) throws AccountException {
        portfolio.exchangeMoney(sourceCurrency, destinationCurrency, amount, 0.01d);
    }

    @Override
    public void transfer(User user, String currency, Double amount) throws AccountException {
        Account from = portfolio.getAccount(currency);
        Account to = user.getPortfolio().getAccount(currency);
        if (from == null) {
            throw new AccountException("doesn't exist", currency);
        }
        if (to == null) {
            throw new AccountException("doesn't exist", currency);
        }
        from.transfer(to, amount, "transfer", 0d);
    }

    @Override
    public void buyStocks(Action action, Double amount) throws AccountException {
        portfolio.buyStock(action, amount, 0d);
    }

    @Override
    public void buyPremium() throws MyException {
        Account usd = portfolio.getAccount("USD");
        if (usd == null) {
            throw new AccountException("doesn't exist", "USD");
        }
        if (usd.getAmount() < 100) {
            throw new InsufficientAmountException("buying premium option");
        }
        usd.takeMoney(100d);
    }

    @Override
    public String details() {
        StringBuilder userString = new StringBuilder("{\"email\":\"" + email + "\"," +
                "\"firstname\":\"" + firstName + "\"," +
                "\"lastname\":\"" + lastName + "\"," +
                "\"address\":\"" + address + "\"," +
                "\"friends\":[");
        for (String friendEmail : friends.keySet()) {
            userString.append("\"").append(friendEmail).append("\",");
        }
        if (!friends.isEmpty()) {
            userString.deleteCharAt(userString.length() - 1);
        }
        userString.append("]");
        userString.append("}");
        return userString.toString();
    }
}
