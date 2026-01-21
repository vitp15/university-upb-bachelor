package org.poo.cb.bank.utils;

import org.poo.cb.bank.EBanca;
import org.poo.cb.exceptions.AccountException;
import org.poo.cb.exceptions.InsufficientAmountException;

import java.util.LinkedHashMap;

public class Portfolio {
    private final LinkedHashMap<String, Account> accounts;
    private final LinkedHashMap<String, MyAction> actions;

    public Portfolio() {
        accounts = new LinkedHashMap<>();
        actions = new LinkedHashMap<>();
    }

    public void addAccount(MyCurrency currency) throws AccountException {
        if (accounts.get(currency.getName()) != null) {
            throw new AccountException("already exists for user", currency.getName());
        }
        accounts.put(currency.getName(), new Account(currency));
    }

    public void addMoney(String currency, Double amount) throws AccountException {
        Account account = accounts.get(currency);
        if (account == null) {
            throw new AccountException("doesn't exist", currency);
        }
        account.addMoney(amount);
    }

    public Account getAccount(String currency) {
        return accounts.get(currency);
    }

    public void exchangeMoney(String sourceCurrency, String destinationCurrency, Double amount, Double commission) throws AccountException {
        Account source = accounts.get(sourceCurrency);
        Account destination = accounts.get(destinationCurrency);
        if (source == null) {
            throw new AccountException("doesn't exist", sourceCurrency);
        }
        if (destination == null) {
            throw new AccountException("doesn't exist", destinationCurrency);
        }
        Double toTake = destination.getCurrency().exchangeIn(source.getCurrency().getName(), amount);
        source.transfer(destination, amount, "exchange", toTake > source.getAmount() / 2 ? commission : 0d);
    }

    public void buyStock(Action action, Double amount, Double discount) throws AccountException {
        Account usd = accounts.get("USD");
        if (usd == null) {
            throw new AccountException("doesn't exist", "USD");
        }
        Double price = amount * action.getCurrentPrice();
        if (discount > 0 && EBanca.getInstance().isRecommended(action)) {
            price -= price * discount;
        }
        if (usd.getAmount() < price) {
            throw new InsufficientAmountException("buying stock");
        }
        usd.takeMoney(price);
        MyAction myAction = actions.get(action.getName());
        if (myAction != null) {
            myAction.addAmount(amount);
        }
        if (myAction == null) {
            actions.put(action.getName(), new MyAction(action, amount));
        }

    }

    @Override
    public String toString() {
        StringBuilder portfolioString = new StringBuilder("{\"stocks\":[");
        for (String key : actions.keySet()) {
            portfolioString.append(actions.get(key)).append(",");
        }
        if (!actions.isEmpty()) {
            portfolioString.deleteCharAt(portfolioString.length() - 1);
        }
        portfolioString.append("],\"accounts\":[");
        for (String key : accounts.keySet()) {
            portfolioString.append(accounts.get(key)).append(",");
        }
        if (!accounts.isEmpty()) {
            portfolioString.deleteCharAt(portfolioString.length() - 1);
        }
        portfolioString.append("]}");
        return portfolioString.toString();
    }
}
