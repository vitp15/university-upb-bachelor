/*
Pentru fiecare țară să se afișeze top 3 cei mai performanți manageri, cu următorul antet:
Țara, nr. clasament, nume manager, departament, criteriu1, criteriu2, criteriu3, scor final
Scorul se calculează astfel:
- pentru managerii cu vechimea mai mare decât media vechimii managerilor din țara respectivă → 1 p
- pentru managerii care au subalterni direcți cu salarii în top 50% salarii din țară → 2 p * numărul poziției ierarhice a managerului în companie (cine nu are manager are rang 1, cine are manager pe cineva cu rang i, are rang i + 1)
- pentru managerii stabili* din punct de vedere al stabilității echipei → 3 p
*Pentru fiecare manager se calculează un indicator de stabilitate al echipei sale, determinat pe baza comportamentului profesional al angajaților direcți din subordinea lui (procentul de schimbare a jobului). Managerul este considerat stabil dacă nivelul său de stabilitate depășește valoarea mediană a aceluiași indicator calculat pentru toți managerii din companie.
*/

-- 1: vechime, vechime medie / tara
-- 2: mediana salariu in tara, daca exista 1 subaltern peste asta
-- 3: pentru fiecare angajat numarul de schimbari de job si mediana schimbarilor de job
-- dictionar[emplyee_id] x criterii

--employee_id in (distinct manager_id)
-- pentru managerii cu vechimea mai mare decât media vechimii managerilor din țara respectivă → 1 p
create table puncte_c1 as
with manager_age as (
   select e.employee_id
        , sysdate - e.hire_date num_days
        , l.country_id
     from employees e
     join departments d on e.department_id = d.DEPARTMENT_ID
     join locations l on l.location_id = d.location_id
    where e.employee_id in (
      select distinct manager_id
        from employees
       where manager_id is not null
   )
)
select *
  from manager_age m
 where num_days >= (
   select avg(num_days)
     from manager_age msq
     where m.country_id = msq.country_id
)

select *
from puncte_c1;

--drop table puncte_c1;

-- pentru managerii care au subalterni direcți cu salarii în top 50% salarii din țară → 2 p * numărul poziției ierarhice a managerului în companie (cine nu are manager are rang 1, cine are manager pe cineva cu rang i, are rang i + 1)
create table puncte_c2 as
with salary_with_country as (
   select e.employee_id
        ,l.country_id
        , e.salary 
        , e.manager_id
     from employees e
     join departments d on e.department_id = d.DEPARTMENT_ID
     join locations l on l.location_id = d.location_id
), median_salary_per_country as (
   select country_id
        , median(salary) median_salary
     from salary_with_country
     group by country_id
), employees_over_50percerent as
(
    select s.*
    from salary_with_country s
    inner join median_salary_per_country ms on ms.country_id = s.country_id
    where s.salary >= ms.median_salary
)
select distinct(manager_id) manager_id, country_id, 2 score
  from employees_over_50percerent ;

select *
from puncte_c2;

-- drop table puncte_c2;

DECLARE
    type nume is table of int index by pls_integer;
    rang_manager nume;

    ok boolean := True;
BEGIN
    for anagajat in (select e.employee_id,
        e.manager_id
     from employees e
    where e.employee_id in (
      select distinct manager_id
        from employees
       where manager_id is not null
   ))
   LOOP
        if anagajat.manager_id is NULL THEN
            rang_manager(anagajat.employee_id) := 1;
        else
            rang_manager(anagajat.employee_id) := 0;
        end if;
    end loop;

    while ok
    LOOP
        ok := False;
        for anagajat in (select e.employee_id,
                e.manager_id
            from employees e
            )
        LOOP
                if (rang_manager.exists(anagajat.employee_id))and (anagajat.manager_id is not null) then
                    if (rang_manager(anagajat.employee_id) = 0 )  and rang_manager(anagajat.manager_id) <> 0 then 
                        rang_manager(anagajat.employee_id) := rang_manager(anagajat.manager_id) + 1;
                        ok := true;
                    end if;
                end if;
            end loop;
    end loop;

     for anagajat in (select e.employee_id,
                e.manager_id
            from employees e
            )
        LOOP
                if (rang_manager.exists(anagajat.employee_id)) then
                    update puncte_c2
                    set score = 2 * rang_manager(anagajat.employee_id)
                    where manager_id = anagajat.employee_id;
                end if;
        end loop;
end;

create table puncte_c3 as
with changes_with_country as (
   select e.employee_id
        ,l.country_id
        , e.manager_id
        , count(*) num_changes
     from employees e
     join departments d on e.department_id = d.DEPARTMENT_ID
     join locations l on l.location_id = d.location_id
     join job_history j on e.employee_id = j.employee_id
     group by e.employee_id
        ,l.country_id
        , e.manager_id
), median_changses_per_country as (
   select country_id
        , median(num_changes) median_num_changes
     from changes_with_country
     group by country_id
), employees_over_50percerent as
(
    select s.*
    from changes_with_country s
    inner join median_changses_per_country ms on ms.country_id = s.country_id
    where s.num_changes >= ms.median_num_changes
)
select distinct(manager_id), country_id,  1 score
  from employees_over_50percerent ;



  select nvl(p1.country_id, nvl(p2.country_id, p3.manager_id))
    , case when p1.manger_id is null then 0 else 1 end p_1
    , nvl(p2.score, 0) p_2
    , nvl(p3.score,0) p_3
    ,case when p1.manger_id is null then 0 else 1 end + nvl(p2.score, 0) + nvl(p3.score,0) as total_score
  from puncte_c1 p1
  full outer join puncte_c2 p2 ON p1.employee_id = p2.manager_id
  full outer join puncte_c3 p3 ON p1.employee_id = p3.manager_id;
/