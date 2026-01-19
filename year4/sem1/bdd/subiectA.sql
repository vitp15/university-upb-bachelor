set SERVEROUTPUT on;

DROP TABLE persons_c1;
CREATE TABLE persons_c1 (
    employee_id NUMBER,
    job_id VARCHAR2(10)
);
DROP TABLE persons_c2;
CREATE TABLE persons_c2 (
    employee_id NUMBER,
    job_id VARCHAR2(10)
);
DROP TABLE persons_c3;
CREATE TABLE persons_c3 (
    employee_id NUMBER,
    job_id VARCHAR2(10)
);

DROP TABLE job_ranking;
CREATE TABLE job_ranking (
    nr_pers_in_c3 NUMBER,
    job_id VARCHAR2(10)
);

DECLARE
    c1 VARCHAR2(1000);
    c2 VARCHAR2(1000);
    c3 VARCHAR2(1000);
    full_name VARCHAR2(1000);
    c3_count NUMBER := 0;
    job_ranking1 NUMBER := 1;
    job_title VARCHAR2(100);
BEGIN
    FOR job IN (SELECT * FROM JOBS)
    LOOP
        FOR empl IN (SELECT * FROM EMPLOYEES
            WHERE 
                JOB_ID = job.JOB_ID 
                AND SALARY = (SELECT MAX(E.SALARY) FROM EMPLOYEES E
                    WHERE E.EMPLOYEE_ID NOT IN (
                            SELECT E1.MANAGER_ID FROM EMPLOYEES E1
                            WHERE E1.MANAGER_ID IS NOT NULL
                        )
                        AND E.JOB_ID = job.JOB_ID)
                AND EMPLOYEE_ID NOT IN (
                    SELECT E2.MANAGER_ID FROM EMPLOYEES E2
                    WHERE E2.MANAGER_ID IS NOT NULL
                )
            )
        LOOP
            INSERT INTO persons_c1 (employee_id, job_id) VALUES (empl.EMPLOYEE_ID, job.JOB_ID);
        END LOOP;

        FOR empl IN (SELECT * FROM EMPLOYEES
            WHERE JOB_ID = job.JOB_ID
            AND EMPLOYEE_ID IN (
                SELECT MANAGER_ID FROM EMPLOYEES
                WHERE MANAGER_ID IS NOT NULL
            )
            AND EMPLOYEE_ID NOT IN (
                SELECT EMPLOYEE_ID FROM JOB_HISTORY
            )
        )
        LOOP
            INSERT INTO persons_c2 (employee_id, job_id) VALUES (empl.EMPLOYEE_ID, job.JOB_ID);
        END LOOP;


        FOR empl IN (SELECT * FROM EMPLOYEES
            WHERE JOB_ID = job.JOB_ID
            AND EMPLOYEE_ID NOT IN (
                SELECT employee_id FROM PERSONS_C1 p1 WHERE p1.JOB_id = job.job_id
            )
            AND EMPLOYEE_ID NOT IN (
                SELECT employee_id FROM PERSONS_C2 p2 WHERE p2.JOB_id = job.job_id
            )
            AND EMPLOYEE_ID NOT IN (
                SELECT H.EMPLOYEE_ID FROM JOB_HISTORY H
                WHERE H.DEPARTMENT_ID != DEPARTMENT_ID
                AND H.EMPLOYEE_ID IS NOT NULL
            )
        )
        LOOP
            if c3 IS NULL THEN
                c3 := 'a';
            ELSE
                c3 := c3 || ';' || 'a';
            END iF;
            INSERT INTO persons_c3 (employee_id, job_id) VALUES (empl.EMPLOYEE_ID, job.job_id);
        END LOOP;
        SELECT COUNT(*) INTO c3_count FROM PERSONS_C3 WHERE JOB_ID = job.job_id;
        INSERT INTO job_ranking (nr_pers_in_c3, JOB_ID) VALUES (c3_count, job.JOB_ID);
        DBMS_OUTPUT.PUT_LINE(job.job_title || ' C1: ' || c1 || ' C2: ' || c2 || ' C3: ' || c3 || ' ' || c3_count);
    END LOOP;

    FOR job_entr IN (SELECT * FROM JOB_RANKING ORDER BY c3_count)
    LOOP
        c1 := NULL;
        c2 := NULL;
        c3 := NULL;
        for p1_entr IN (SELECT * FROM PERSONS_C1 WHERE JOB_ID = job_entr.job_id)
        LOOP
            SELECT FIRST_NAME || ' ' || LAST_NAME INTO full_name FROM EMPLOYEES WHERE EMPLOYEE_ID = p1_entr.EMPLOYEE_ID;
            if c1 IS NULL THEN
                c1 := full_name;
            ELSE
                c1 := c1 || ';' || full_name;
            END iF;
        END LOOP;

        for p2_entr IN (SELECT * FROM PERSONS_C2 WHERE JOB_ID = job_entr.job_id)
        LOOP
            SELECT FIRST_NAME || ' ' || LAST_NAME INTO full_name FROM EMPLOYEES WHERE EMPLOYEE_ID = p2_entr.EMPLOYEE_ID;
            if c2 IS NULL THEN
                c2 := full_name;
            ELSE
                c2:= c2 || ';' || full_name;
            END iF;
        END LOOP;

        for p3_entr IN (SELECT * FROM PERSONS_C3 WHERE JOB_ID = job_entr.job_id)
        LOOP
            SELECT FIRST_NAME || ' ' || LAST_NAME INTO full_name FROM EMPLOYEES WHERE EMPLOYEE_ID = p3_entr.EMPLOYEE_ID;
            if c3 IS NULL THEN
                c3 := full_name;
            ELSE
                c3 := c3 || ';' || full_name;
            END iF;
        END LOOP;

        SELECT JOB_TITLE INTO job_title FROM JOBS WHERE JOB_ID = job_entr.JOB_ID;

        DBMS_OUTPUT.PUT_LINE(job_title || ' C1: ' || c1 || ' C2: ' || c2 || ' C3: ' || c3 || ' ' || job_ranking1);
        job_ranking1 := job_ranking1 + 1;
    END LOOP;
END;
/
