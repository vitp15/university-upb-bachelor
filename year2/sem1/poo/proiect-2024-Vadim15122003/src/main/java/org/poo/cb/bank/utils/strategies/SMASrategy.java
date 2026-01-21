package org.poo.cb.bank.utils.strategies;

import org.poo.cb.bank.utils.Action;

import java.util.ArrayList;
import java.util.HashMap;

public class SMASrategy implements Strategy {
    @Override
    public ArrayList<Action> recommendedActions(HashMap<String, Action> allActions) {
        ArrayList<Action> recommendedActions = new ArrayList<>();
        for (String key : allActions.keySet()) {
            Action action = allActions.get(key);
            Double firstFive = 0d;
            Double firstTen = 0d;
            int i = 0;
            for (Double val : action.getLastValues()) {
                firstTen += val;
                i++;
                if (i == 5) {
                    firstFive = firstTen;
                }
            }
            Double avgFive = firstFive / 5;
            Double avgTen = firstTen / 10;
            if (avgFive > avgTen) {
                recommendedActions.add(action);
            }
        }
        return recommendedActions;
    }
}
