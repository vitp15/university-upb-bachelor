CREATE OR REPLACE PACKAGE money_manager AS
    TYPE t_cursor IS REF CURSOR;

    PROCEDURE add_income(p_desc VARCHAR2, p_amount NUMBER, p_acc_id NUMBER, p_cat_id NUMBER);
    PROCEDURE add_expense(p_desc VARCHAR2, p_amount NUMBER, p_acc_id NUMBER, p_cat_id NUMBER);
    PROCEDURE add_transfer(p_src_id NUMBER, p_dst_id NUMBER, p_amount NUMBER, p_rate NUMBER, p_desc VARCHAR2);

    PROCEDURE get_accounts(p_cursor OUT t_cursor);
    PROCEDURE get_categories(p_type VARCHAR2, p_cursor OUT t_cursor);
    PROCEDURE get_history_inc_exp(p_cursor OUT t_cursor);
    PROCEDURE get_history_transfers(p_cursor OUT t_cursor);

    
    -- Raport A: Bugete in Pericol (Complexitate ~6)
    -- Afiseaza bugetele unde s-a consumat mai mult de 70% din limita
    PROCEDURE report_budget_alerts(p_cursor OUT t_cursor);

    -- Raport B: Top Categorii in Luna Curenta (Complexitate ~6)
    -- Grupeaza cheltuielile pe categorii doar din luna curenta
    PROCEDURE report_monthly_top(p_cursor OUT t_cursor);

    -- Raport C: Balanta Flux de Numerar per Cont (Complexitate ~7)
    -- Calculeaza Venituri vs Cheltuieli vs Transferuri pentru fiecare cont in luna curenta
    PROCEDURE report_net_flow(p_cursor OUT t_cursor);

END money_manager;
/

CREATE OR REPLACE PACKAGE BODY money_manager AS

    PROCEDURE add_income(p_desc VARCHAR2, p_amount NUMBER, p_acc_id NUMBER, p_cat_id NUMBER) IS
        v_id NUMBER;
    BEGIN
        INSERT INTO incomes (description, amount, account_id) VALUES (p_desc, p_amount, p_acc_id) RETURNING id INTO v_id;
        INSERT INTO income_details (income_id, category_id, amount) VALUES (v_id, p_cat_id, p_amount);
    END;

    PROCEDURE add_expense(p_desc VARCHAR2, p_amount NUMBER, p_acc_id NUMBER, p_cat_id NUMBER) IS
        v_id NUMBER;
    BEGIN
        INSERT INTO expenses (description, amount, account_id) VALUES (p_desc, p_amount, p_acc_id) RETURNING id INTO v_id;
        INSERT INTO expense_details (expense_id, category_id, amount) VALUES (v_id, p_cat_id, p_amount);
    END;

    PROCEDURE add_transfer(p_src_id NUMBER, p_dst_id NUMBER, p_amount NUMBER, p_rate NUMBER, p_desc VARCHAR2) IS
    BEGIN
        INSERT INTO transfer_history (from_account_id, to_account_id, amount, exchange_rate, description) 
        VALUES (p_src_id, p_dst_id, p_amount, p_rate, p_desc);
    END;

    PROCEDURE get_accounts(p_cursor OUT t_cursor) IS
    BEGIN
        OPEN p_cursor FOR SELECT id, name, sum, currency FROM accounts ORDER BY id;
    END;

    PROCEDURE get_categories(p_type VARCHAR2, p_cursor OUT t_cursor) IS
    BEGIN
        OPEN p_cursor FOR 
            SELECT id, name 
            FROM categories 
            WHERE type = p_type 
            ORDER BY name;
    END;

    PROCEDURE get_history_inc_exp(p_cursor OUT t_cursor) IS
    BEGIN
        OPEN p_cursor FOR
            SELECT * FROM (
                SELECT 'INCOME' as type, description, amount, account_id, timestamp FROM incomes
                UNION ALL
                SELECT 'EXPENSE' as type, description, amount, account_id, timestamp FROM expenses
            ) t JOIN accounts a ON t.account_id = a.id ORDER BY t.timestamp DESC;
    END;

    PROCEDURE get_history_transfers(p_cursor OUT t_cursor) IS
    BEGIN
        OPEN p_cursor FOR
            SELECT t.id, t.description, t.amount, a1.name, a2.name, t.timestamp
            FROM transfer_history t
            JOIN accounts a1 ON t.from_account_id = a1.id
            JOIN accounts a2 ON t.to_account_id = a2.id
            ORDER BY t.timestamp DESC;
    END;

    -- RAPORT A: Bugete (Complexitate: 3 Joins + Where + GroupBy + Having)
    PROCEDURE report_budget_alerts(p_cursor OUT t_cursor) IS
    BEGIN
        OPEN p_cursor FOR
            SELECT c.name as categorie, 
                   b.limit_amount as limita, 
                   b.current_amount as consumat,
                   (b.current_amount - b.limit_amount) as depasire
            FROM budgets b
            JOIN categories c ON b.category_id = c.id
            JOIN expense_details ed ON ed.category_id = c.id
            JOIN expenses e ON ed.expense_id = e.id
            WHERE b.active = 1
            GROUP BY c.name, b.limit_amount, b.current_amount
            HAVING b.current_amount > (b.limit_amount * 0.7) -- Alerta la 70% consum
            ORDER BY consumat DESC;
    END;

    -- RAPORT B: Top Categorii Luna Curenta (Complexitate: 3 Joins + Where + GroupBy + Having)
    PROCEDURE report_monthly_top(p_cursor OUT t_cursor) IS
    BEGIN
        OPEN p_cursor FOR
            SELECT c.name, 
                   SUM(ed.amount) as total_cheltuit, 
                   COUNT(e.id) as nr_tranzactii
            FROM expenses e
            JOIN expense_details ed ON e.id = ed.expense_id
            JOIN categories c ON ed.category_id = c.id
            JOIN accounts a ON e.account_id = a.id
            -- Doar luna curenta (Mai mare ca prima zi a lunii)
            WHERE e.timestamp >= TRUNC(SYSDATE, 'MM')
            GROUP BY c.name
            HAVING SUM(ed.amount) > 0
            ORDER BY total_cheltuit DESC;
    END;

    -- RAPORT C: Net Flow pe Conturi (Complexitate: 4 Left Joins + GroupBy + Having + 4 Where)
    PROCEDURE report_net_flow(p_cursor OUT t_cursor) IS
    BEGIN
        OPEN p_cursor FOR
            SELECT a.name,
                   a.currency,
                   -- Total Intrari: Venituri + Bani veniti din Transfer
                   (NVL(SUM(DISTINCT i.amount), 0) + NVL(SUM(DISTINCT ti.amount * ti.exchange_rate), 0)) as total_in,
                   -- Total Iesiri: Cheltuieli + Bani plecati din Transfer
                   (NVL(SUM(DISTINCT e.amount), 0) + NVL(SUM(DISTINCT to_tr.amount), 0)) as total_out,
                   -- Diferenta (Net)
                   (NVL(SUM(DISTINCT i.amount), 0) + NVL(SUM(DISTINCT ti.amount * ti.exchange_rate), 0)) -
                   (NVL(SUM(DISTINCT e.amount), 0) + NVL(SUM(DISTINCT to_tr.amount), 0)) as net_result
            FROM accounts a
            LEFT JOIN (SELECT * FROM incomes WHERE timestamp >= TRUNC(SYSDATE, 'MM')) i 
                ON a.id = i.account_id
            LEFT JOIN (SELECT * FROM expenses WHERE timestamp >= TRUNC(SYSDATE, 'MM')) e 
                ON a.id = e.account_id
            LEFT JOIN (SELECT * FROM transfer_history WHERE timestamp >= TRUNC(SYSDATE, 'MM')) to_tr 
                ON a.id = to_tr.from_account_id
            LEFT JOIN (SELECT * FROM transfer_history WHERE timestamp >= TRUNC(SYSDATE, 'MM')) ti 
                ON a.id = ti.to_account_id
            GROUP BY a.name, a.currency
            HAVING (NVL(SUM(DISTINCT i.amount), 0) + NVL(SUM(DISTINCT e.amount), 0)) > 0
            ORDER BY net_result DESC;
    END;

END money_manager;
/