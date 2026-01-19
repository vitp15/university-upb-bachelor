set SERVEROUTPUT on;

CREATE GLOBAL TEMPORARY TABLE temp_top_manageri (
    nume_manager VARCHAR2(100),
    nume_tara    VARCHAR2(100),
    nume_dept    VARCHAR2(100),
    c1           NUMBER,
    c2           NUMBER,
    c3           NUMBER,
    scor_final   NUMBER
);

DECLARE
    name_manager VARCHAR2(100);
    name_country COUNTRIES.COUNTRY_NAME%TYPE;
    dept_name DEPARTMENTS.DEPARTMENT_NAME%TYPE;
    crit_1 NUMBER(5);
    crit_2 NUMBER(5);
    crit_3 NUMBER(5);
    final_score NUMBER(5);
    rank_nr NUMBER(5);
    med_per_country NUMBER(5, 2);
    date_now DATE := SYSDATE;
    min_sal_tresh Number(5);
    nr_subalterni_in_top NUMBER(5);
    v_temp_mgr_id NUMBER(5);
    v_global_median_stab NUMBER(5, 2);
    v_manager_stab NUMBER(5, 2);
    v_count_total_sub NUMBER(5);
    v_count_unstable_sub NUMBER(5);
BEGIN
    SELECT MEDIAN(ratio_stabilitate) INTO v_global_median_stab
    FROM (
        SELECT manager_id,
               (COUNT(e.employee_id) - COUNT(DISTINCT jh.employee_id)) / NULLIF(COUNT(e.employee_id), 0) as ratio_stabilitate
        FROM employees e
        LEFT JOIN job_history jh ON e.employee_id = jh.employee_id
        WHERE e.manager_id IS NOT NULL
        GROUP BY e.manager_id
    );

    FOR tara in (SELECT * FROM COUNTRIES)
    LOOP
        DELETE FROM temp_top_manageri;
        name_country := tara.COUNTRY_NAME;
        SELECT AVG(MONTHS_BETWEEN(SYSDATE, HIRE_DATE) / 12) INTO med_per_country FROM EMPLOYEES
            WHERE EMPLOYEE_ID IN (
                SELECT DISTINCT MANAGER_ID FROM DEPARTMENTS
                WHERE LOCATION_ID IN (
                    SELECT LOCATION_ID FROM LOCATIONS
                    WHERE COUNTRY_ID = tara.COUNTRY_ID
                ) AND MANAGER_ID is not null AND MANAGER_ID = EMPLOYEE_ID
            );
        SELECT MIN(ex.SALARY) INTO min_sal_tresh FROM (SELECT SALARY, FIRST_NAME FROM EMPLOYEES 
            JOIN DEPARTMENTS ON EMPLOYEES.DEPARTMENT_ID = DEPARTMENTS.DEPARTMENT_ID
            JOIN LOCATIONS ON DEPARTMENTS.LOCATION_ID = LOCATIONS.LOCATION_ID
            WHERE COUNTRY_ID = tara.COUNTRY_ID
            AND ROWNUM <= (
                SELECT ROUND(COUNT(*) / 2) FROM EMPLOYEES
                    JOIN DEPARTMENTS ON EMPLOYEES.DEPARTMENT_ID = DEPARTMENTS.DEPARTMENT_ID
                    JOIN LOCATIONS ON DEPARTMENTS.LOCATION_ID = LOCATIONS.LOCATION_ID
                    WHERE COUNTRY_ID = tara.COUNTRY_ID
            )
            ORDER BY SALARY DESC) ex;
        for manager in (
            SELECT * FROM EMPLOYEES
            WHERE EMPLOYEE_ID IN (
                SELECT DISTINCT MANAGER_ID FROM DEPARTMENTS
                WHERE LOCATION_ID IN (
                    SELECT LOCATION_ID FROM LOCATIONS
                    WHERE COUNTRY_ID = tara.COUNTRY_ID
                ) AND MANAGER_ID is not null AND MANAGER_ID = EMPLOYEE_ID
            )
        )
        LOOP
            name_manager := manager.FIRST_NAME || ' ' || manager.LAST_NAME;
            SELECT DEPARTMENT_NAME INTO dept_name FROM DEPARTMENTS WHERE DEPARTMENT_ID = manager.DEPARTMENT_ID AND ROWNUM = 1;
            if ROUND(MONTHS_BETWEEN(date_now, manager.HIRE_DATE) / 12, 2) > med_per_country THEN
                crit_1 := 1;
            ELSE
                crit_1 := 0;
            END IF;

            SELECT COUNT(*) INTO nr_subalterni_in_top FROM EMPLOYEES
                WHERE MANAGER_ID = manager.EMPLOYEE_ID AND SALARY >= min_sal_tresh;

            rank_nr := 1;
            v_temp_mgr_id := manager.MANAGER_ID;

            WHILE v_temp_mgr_id IS NOT NULL LOOP
                rank_nr := rank_nr + 1;
                
                SELECT MANAGER_ID INTO v_temp_mgr_id 
                FROM EMPLOYEES 
                WHERE EMPLOYEE_ID = v_temp_mgr_id;
            END LOOP;

            if nr_subalterni_in_top > 0 THEN
                crit_2 := 2 * rank_nr;
            ELSE
                crit_2 := 0;
            END IF;

            SELECT COUNT(*) INTO v_count_total_sub FROM EMPLOYEES
                WHERE MANAGER_ID = manager.EMPLOYEE_ID;

            SELECT COUNT(DISTINCT JOB_HISTORY.EMPLOYEE_ID) INTO v_count_unstable_sub FROM JOB_HISTORY
            JOIN EMPLOYEES ON JOB_HISTORY.EMPLOYEE_ID = EMPLOYEES.EMPLOYEE_ID
            WHERE EMPLOYEES.MANAGER_ID = manager.EMPLOYEE_ID;
            if v_count_total_sub = 0 THEN
                v_manager_stab := 0;
            ELSE
                v_manager_stab := (v_count_total_sub - v_count_unstable_sub) / v_count_total_sub;

                if v_manager_stab >= v_global_median_stab THEN
                    crit_3 := 3;
                ELSE
                    crit_3 := 0;
                END IF;
            END IF;
            final_score := crit_1 + crit_2 + crit_3;

            INSERT INTO temp_top_manageri (nume_manager, nume_tara, nume_dept, c1, c2, c3, scor_final)
            VALUES (name_manager, name_country, dept_name, crit_1, crit_2, crit_3, final_score);
            -- DBMS_OUTPUT.PUT_LINE(name_manager || ' ' || name_country || ' ' || dept_name || ' ' || crit_1 || ' ' || crit_2 || ' ' || crit_3 || ' ' || final_score);
        END LOOP;
        FOR manager in (SELECT * FROM temp_top_manageri WHERE ROWNUM <= 3 ORDER BY scor_final DESC)
        LOOP
            DBMS_OUTPUT.PUT_LINE(manager.nume_manager || ' ' || manager.nume_tara || ' ' || manager.nume_dept || ' ' || manager.c1 || ' ' || manager.c2 || ' ' || manager.c3 || ' ' || manager.scor_final);
        END LOOP;
    END LOOP;
END;
/
