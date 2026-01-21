package org.poo.cb.bank.utils;

import java.util.LinkedList;

public class Action {
    private final String name;
    private final LinkedList<Double> lastValues;

    public Action(String name) {
        this.name = name;
        lastValues = new LinkedList<>();
    }

    public String getName() {
        return name;
    }

    public LinkedList<Double> getLastValues() {
        return lastValues;
    }

    public void updateValue(Double value) {
        lastValues.push(value);
        while (lastValues.size() > 10) {
            lastValues.removeLast();
        }
    }

    public Double getCurrentPrice() {
        return lastValues.getFirst();
    }

    @Override
    public String toString() {
        return name;
    }
}
