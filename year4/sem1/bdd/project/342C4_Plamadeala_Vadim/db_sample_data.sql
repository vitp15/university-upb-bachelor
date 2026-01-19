DELETE FROM transfer_history;
DELETE FROM expense_details;
DELETE FROM income_details;
DELETE FROM expenses;
DELETE FROM incomes;
DELETE FROM budgets;
DELETE FROM categories;
DELETE FROM accounts;
COMMIT;

INSERT INTO accounts (name, sum, currency) VALUES ('Card Salariu', 500, 'RON');
INSERT INTO accounts (name, sum, currency) VALUES ('Portofel', 100, 'RON');
INSERT INTO accounts (name, sum, currency) VALUES ('Economii', 2000, 'EUR');

INSERT INTO categories (name, type) VALUES ('Salariu', 'INCOME');
INSERT INTO categories (name, type) VALUES ('Freelance', 'INCOME');
INSERT INTO categories (name, type) VALUES ('Cadou', 'INCOME');
INSERT INTO categories (name, type) VALUES ('Mancare', 'EXPENSE');
INSERT INTO categories (name, type) VALUES ('Chirie', 'EXPENSE');
INSERT INTO categories (name, type) VALUES ('Distractie', 'EXPENSE');
INSERT INTO categories (name, type) VALUES ('Haine', 'EXPENSE');
INSERT INTO categories (name, type) VALUES ('Utilitati', 'EXPENSE');

COMMIT;

DECLARE 
    v_c NUMBER; 
BEGIN 
    SELECT id INTO v_c FROM categories WHERE name='Mancare'; 
    INSERT INTO budgets (name, category_id, limit_amount) VALUES ('Mancare', v_c, 1500); 
    
    SELECT id INTO v_c FROM categories WHERE name='Distractie'; 
    INSERT INTO budgets (name, category_id, limit_amount) VALUES ('Distractie', v_c, 300); 
    
    SELECT id INTO v_c FROM categories WHERE name='Chirie'; 
    INSERT INTO budgets (name, category_id, limit_amount) VALUES ('Chirie', v_c, 2000); 
    
    COMMIT;
END;
/

DECLARE
    PROCEDURE add_inc_safe(p_desc VARCHAR2, p_amt NUMBER, p_acc_name VARCHAR2, p_cat_name VARCHAR2) IS
        v_acc_id NUMBER;
        v_cat_id NUMBER;
    BEGIN
        SELECT id INTO v_acc_id FROM accounts WHERE name = p_acc_name;
        SELECT id INTO v_cat_id FROM categories WHERE name = p_cat_name;
        money_manager.add_income(p_desc, p_amt, v_acc_id, v_cat_id);
    END;

    PROCEDURE add_exp_safe(p_desc VARCHAR2, p_amt NUMBER, p_acc_name VARCHAR2, p_cat_name VARCHAR2) IS
        v_acc_id NUMBER;
        v_cat_id NUMBER;
    BEGIN
        SELECT id INTO v_acc_id FROM accounts WHERE name = p_acc_name;
        SELECT id INTO v_cat_id FROM categories WHERE name = p_cat_name;
        money_manager.add_expense(p_desc, p_amt, v_acc_id, v_cat_id);
    END;

    PROCEDURE add_tr_safe(p_src VARCHAR2, p_dst VARCHAR2, p_amt NUMBER, p_rate NUMBER, p_desc VARCHAR2) IS
        v_src_id NUMBER;
        v_dst_id NUMBER;
    BEGIN
        SELECT id INTO v_src_id FROM accounts WHERE name = p_src;
        SELECT id INTO v_dst_id FROM accounts WHERE name = p_dst;
        money_manager.add_transfer(v_src_id, v_dst_id, p_amt, p_rate, p_desc);
    END;

BEGIN
    add_inc_safe('Salariu Luna Trecuta', 4000, 'Card Salariu', 'Salariu');
    add_exp_safe('Chirie Luna Trecuta', 1800, 'Card Salariu', 'Chirie');
    
    add_inc_safe('Salariu Octombrie', 4500, 'Card Salariu', 'Salariu');
    add_inc_safe('Proiect Web', 800, 'Card Salariu', 'Freelance');
    add_inc_safe('Vandut bicicleta', 300, 'Portofel', 'Cadou');
    
    add_exp_safe('Lidl Weekly', 400, 'Card Salariu', 'Mancare');
    add_exp_safe('Factura Lumina', 150, 'Card Salariu', 'Utilitati');
    add_exp_safe('Iesire Pizza', 120, 'Portofel', 'Distractie');
    add_exp_safe('Cinema', 80, 'Portofel', 'Distractie');
    add_exp_safe('Geaca Iarna', 250, 'Card Salariu', 'Haine');
    add_exp_safe('Mega Image', 50, 'Portofel', 'Mancare');

    add_tr_safe('Card Salariu', 'Economii', 1000, 0.2, 'Depunere Economii');
    add_tr_safe('Card Salariu', 'Portofel', 200, 1, 'Retragere Cash');

    COMMIT;
END;
/
