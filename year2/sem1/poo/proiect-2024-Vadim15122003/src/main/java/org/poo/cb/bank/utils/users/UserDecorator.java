package org.poo.cb.bank.utils.users;

import org.poo.cb.bank.utils.Action;
import org.poo.cb.bank.utils.MyCurrency;
import org.poo.cb.bank.utils.Portfolio;
import org.poo.cb.exceptions.AccountException;
import org.poo.cb.exceptions.EmailException;
import org.poo.cb.exceptions.MyException;

import java.util.HashMap;

public class UserDecorator implements User {
    private final User user;

    public UserDecorator(User user) {
        this.user = user;
    }

    public User getUser() {
        return user;
    }

    @Override
    public String getEmail() {
        return user.getEmail();
    }

    @Override
    public String getFirstName() {
        return user.getFirstName();
    }

    @Override
    public String getLastName() {
        return user.getLastName();
    }

    @Override
    public String getAddress() {
        return user.getAddress();
    }

    @Override
    public Portfolio getPortfolio() {
        return user.getPortfolio();
    }

    @Override
    public HashMap<String, User> getFriends() {
        return user.getFriends();
    }

    @Override
    public void addFriend(User friend) throws EmailException {
        user.addFriend(friend);
    }

    @Override
    public boolean isFriend(String email) {
        return user.isFriend(email);
    }

    @Override
    public void addAccount(MyCurrency currency) throws AccountException {
        user.addAccount(currency);
    }

    @Override
    public void addMoney(String currency, Double amount) throws AccountException {
        user.addMoney(currency, amount);
    }

    @Override
    public void exchangeMoney(String sourceCurrency, String destinationCurrency, Double amount) throws AccountException {
        user.exchangeMoney(sourceCurrency, destinationCurrency, amount);
    }

    @Override
    public void transfer(User user, String currency, Double amount) throws AccountException {
        user.transfer(user, currency, amount);
    }

    @Override
    public void buyStocks(Action action, Double amount) throws AccountException {
        user.buyStocks(action, amount);
    }

    @Override
    public void buyPremium() throws MyException {
        user.buyPremium();
    }

    @Override
    public String details() {
        return user.details();
    }
}
