package org.poo.cb.bank.utils.strategies;

import org.poo.cb.bank.utils.Action;

import java.util.ArrayList;
import java.util.HashMap;

public class Context {
    private Strategy strategy;

    public Context(Strategy strategy) {
        this.strategy = strategy;
    }

    public Strategy getStrategy() {
        return strategy;
    }

    public void setStrategy(Strategy strategy) {
        this.strategy = strategy;
    }

    public ArrayList<Action> getRecommendedActions(HashMap<String, Action> allActions) {
        return strategy.recommendedActions(allActions);
    }
}
