package org.poo.cb.bank.utils.strategies;

import org.poo.cb.bank.utils.Action;

import java.util.ArrayList;
import java.util.HashMap;

public interface Strategy {
    ArrayList<Action> recommendedActions(HashMap<String, Action> allActions);
}
