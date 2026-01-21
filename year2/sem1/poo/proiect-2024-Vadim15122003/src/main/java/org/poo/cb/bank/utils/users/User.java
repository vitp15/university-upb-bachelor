package org.poo.cb.bank.utils.users;

import org.poo.cb.bank.utils.Action;
import org.poo.cb.bank.utils.MyCurrency;
import org.poo.cb.bank.utils.Portfolio;
import org.poo.cb.exceptions.AccountException;
import org.poo.cb.exceptions.EmailException;
import org.poo.cb.exceptions.MyException;

import java.util.HashMap;

public interface User {
    String getEmail();

    String getFirstName();

    String getLastName();

    String getAddress();

    Portfolio getPortfolio();

    HashMap<String, User> getFriends();

    void addFriend(User friend) throws EmailException;

    boolean isFriend(String email);

    void addAccount(MyCurrency currency) throws AccountException;

    void addMoney(String currency, Double amount) throws AccountException;

    void exchangeMoney(String sourceCurrency, String destinationCurrency, Double amount) throws AccountException;

    void transfer(User user, String currency, Double amount) throws AccountException;

    void buyStocks(Action action, Double amount) throws AccountException;

    void buyPremium() throws MyException;

    String details();
}
