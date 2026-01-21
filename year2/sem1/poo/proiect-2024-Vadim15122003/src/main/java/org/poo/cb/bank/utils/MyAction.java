package org.poo.cb.bank.utils;

public class MyAction {
    private final Action action;
    private Double amount;

    public MyAction(Action action) {
        this.action = action;
        this.amount = 0d;
    }

    public MyAction(Action action, Double amount) {
        this.action = action;
        this.amount = amount;
    }

    public Action getAction() {
        return action;
    }

    public Double getAmount() {
        return amount;
    }

    public void addAmount(Double amount) {
        this.amount += amount;
    }

    @Override
    public String toString() {
        return "{\"stockName\":\"" + action + "\"," +
                "\"amount\":" + amount.intValue() + "}";
    }
}
