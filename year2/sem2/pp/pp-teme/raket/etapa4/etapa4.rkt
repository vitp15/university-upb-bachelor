#lang racket
(require "suffix-tree-stream.rkt")
(require "collection.rkt")

(provide (all-defined-out))

;; Vom prelua toate funcțiile din etapele 1-3 (exceptând
;; longest-common-substring, care nu beneficiază de 
;; reprezentarea ca flux întrucât parcurge tot arborele)
;; și le vom adapta la noua reprezentare a unui ST.
;;
;; Pentru că un ST este construit pornind de la o colecție
;; de sufixe și pentru că ne dorim să nu calculăm toate
;; sufixele decât dacă este nevoie, vom modifica toate
;; funcțiile care prelucrau liste de sufixe pentru a
;; prelucra fluxuri de sufixe.
;;
;; Obs: fără această modificare a listelor de sufixe în
;; fluxuri de sufixe, și presupunând că am manipulat
;; arborii de sufixe doar prin interfața definită în
;; fișierul suffix-tree (respectând astfel bariera de 
;; abstractizare), ar trebui să alterăm doar funcția 
;; suffixes->st care este practic un constructor pentru
;; tipul ST.
;; Din cauza transformării listelor de sufixe în fluxuri,
;; avem mult mai multe implementări de modificat.
;; Puteam evita acest lucru? Da, utilizând conceptul de
;; colecție de sufixe de la început (în loc să presupunem
;; că ele vor fi prelucrate ca liste). În loc de cons,
;; car, cdr, map, filter, etc. am fi folosit de fiecare
;; dată collection-cons, collection-first, ... etc. -
;; aceste funcții fiind definite într-o bibliotecă
;; inițială ca fiind echivalentele lor pe liste, și
;; redefinite ulterior în stream-cons, stream-first,
;; ... etc. Operatorii pe colecții de sufixe ar fi 
;; folosit, desigur, doar funcții de tip collection-.
;;
;; Am ales să nu procedăm astfel pentru că ar fi provocat
;; confuzie la momentul respectiv (când chiar operatorii
;; pe liste erau o noutate) și pentru a vă da ocazia să
;; faceți singuri acest "re-design".


; TODO
; Copiați din etapele anterioare implementările funcțiilor
; de mai jos și modificați-le astfel:
; - Toate funcțiile care lucrează cu liste de sufixe vor
;   lucra cu un nou tip de date Collection, ai cărui
;   constructori și operatori vor fi definiți de voi
;   în fișierul collection.rkt.
; - Pentru toate funcțiile, trebuie să vă asigurați că
;   este respectată bariera de abstractizare (atât în 
;   cazul tipului ST cât și în cazul tipului Collection).
; Obs: cu cât mai multe funcții rămân nemodificate, cu atât
; este mai bine (înseamnă că design-ul inițial a fost bun).

(define (longest-common-prefix w1 w2)
  (lng-cmn-prfx '() w1 w2))

(define (lng-cmn-prfx pref w1 w2)
  (if (or (null? w1) (null? w2) (not (equal? (car w1) (car w2))))
      (list (reverse pref) w1 w2)
      (lng-cmn-prfx (cons (car w1) pref) (cdr w1) (cdr w2))))


; am schimbat, în numele funcției, cuvântul list în
; cuvântul collection
(define (longest-common-prefix-of-collection words)
  (if (collection-empty? words)
      null
      (lng-cmn-prfx-collection (collection-car words) (collection-cdr words))))

(define (lng-cmn-prfx-collection pref words)
  (if (or (collection-empty? words) (null? pref))
      pref
      (lng-cmn-prfx-collection (car (longest-common-prefix pref (collection-car words))) (collection-cdr words))))


(define (match-pattern-with-label st pattern)

  (let* ((branch (get-ch-branch st (car pattern)))
         (result (if branch
                     (longest-common-prefix (car branch) pattern)
                     #f)))
    (if (and branch (not (null? (car result)))) 
        (if (and (equal? (car result) pattern) (null? (caddr result)))
            #t
            (if (null? (cadr result))
                (list (get-branch-label branch) (caddr result) (get-branch-subtree branch))
                (list #f (car result))))
        (list #f null))))


(define (st-has-pattern? st pattern)
  (let ((res (match-pattern-with-label st pattern)))
    (if (equal? res #t)
        #t
        (and (car res)
             (st-has-pattern? (caddr res) (cadr res))))))


(define (get-suffixes text)
  (if (null? text)
      empty-collection
      (collection-cons text (get-suffixes (cdr text)))))


(define (get-ch-words words ch)
  (if (collection-empty? words)
      empty-collection
      (collection-filter (λ (word) (and (not (null? word)) (equal? ch (car word)))) words)))


(define (ast-func suffixes)
  (let ((label (car (collection-car suffixes))))
    (if (collection-empty? suffixes)
        empty-collection
        (cons (list label) (collection-map (λ (el) (cdr el)) suffixes)))))


(define (cst-func suffixes)
  (let ((label (longest-common-prefix-of-collection suffixes)))
    (if (collection-empty? suffixes)
        empty-collection
        (cons label (collection-map (λ (el) (drop el (length label))) suffixes)))))


; considerați că și parametrul alphabet este un flux
; (desigur, și suffixes este un flux, fiind o colecție
; de sufixe)
(define (suffixes->st labeling-func suffixes alphabet)
  (collection-filter (λ (branch)
                       (not (null? branch)))
                     (collection-map (λ (ch)
                                       (suffixes->branch labeling-func suffixes ch alphabet))
                                     alphabet)))

(define (suffixes->branch labeling-func suffixes ch org-alphabet)
  (let* ((curr-suffixes (get-ch-words suffixes ch))
         (curr-ram (if (collection-empty? curr-suffixes)
                       null
                       (labeling-func curr-suffixes)))
         (curr-ram-suffixes (if (null? curr-ram)
                                null
                                (cdr curr-ram))))
    (if (null? curr-ram)
        null
        (cons (car curr-ram) (suffixes->st labeling-func curr-ram-suffixes org-alphabet)))))


; nu uitați să convertiți alfabetul într-un flux
(define (text->st labeling-func)
  (λ (text)
    (let* ((text$ (append text (list #\$)))
           (suffixes (get-suffixes text$))
           (alphabet (list->collection (sort (remove-duplicates text$) char<?))))
      (suffixes->st labeling-func suffixes alphabet))))


(define text->ast
  (text->st ast-func))


(define text->cst
  (text->st cst-func))


; dacă ați respectat bariera de abstractizare,
; această funcție va rămâne nemodificată.
(define (substring? text pattern)
  (st-has-pattern? (text->ast text) pattern))


; dacă ați respectat bariera de abstractizare,
; această funcție va rămâne nemodificată.
(define (repeated-substring-of-given-length text len)
  (let* ((st (text->cst text))
         (res (repeated-substring-in-st st len null)))
    (and (not (null? res)) res)))

(define (repeated-substring-in-st st len acc)
  (if (st-empty? st)
      null
      (let ((res (repeated-substring-in-branch (first-branch st) len)))
        (if (null? res)
            (repeated-substring-in-st (other-branches st) len acc)
            (append acc res)))))

(define (repeated-substring-in-branch branch len)
  (let* ((label (get-branch-label branch))
         (label-len (length label)))
    (if (st-empty? (get-branch-subtree branch))
        null
        (if (>= label-len len)
            (take label len)
            (repeated-substring-in-st (get-branch-subtree branch) (- len label-len) label)))))
