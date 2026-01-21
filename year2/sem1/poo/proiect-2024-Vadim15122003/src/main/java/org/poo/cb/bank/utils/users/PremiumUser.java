package org.poo.cb.bank.utils.users;

import org.poo.cb.bank.utils.Action;
import org.poo.cb.exceptions.AccountException;
import org.poo.cb.exceptions.MyException;

public class PremiumUser extends UserDecorator {
    public PremiumUser(User user) {
        super(user);
    }

    @Override
    public void exchangeMoney(String sourceCurrency, String destinationCurrency, Double amount) throws AccountException {
        getUser().getPortfolio().exchangeMoney(sourceCurrency, destinationCurrency, amount, 0d);
    }

    @Override
    public void buyStocks(Action action, Double amount) throws AccountException {
        getUser().getPortfolio().buyStock(action, amount, 0.05d);
    }

    @Override
    public void buyPremium() throws MyException {
        throw new MyException("User with email " + getEmail() + " is already a premium user");
    }

    @Override
    public String details() {
        StringBuilder userString = new StringBuilder("{\"email\":\"" + getEmail() + "\"," +
                "\"firstname\":\"" + getFirstName() + "\"," +
                "\"lastname\":\"" + getLastName() + "\"," +
                "\"premium\":\"true\"," +
                "\"address\":\"" + getAddress() + "\"," +
                "\"friends\":[");
        for (String friendEmail : getFriends().keySet()) {
            userString.append("\"").append(friendEmail).append("\",");
        }
        if (!getFriends().isEmpty()) {
            userString.deleteCharAt(userString.length() - 1);
        }
        userString.append("]");
        userString.append("}");
        return userString.toString();
    }
}
