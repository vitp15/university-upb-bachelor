#lang racket
(require "suffix-tree.rkt")
(require "etapa1.rkt")
(require "etapa2.rkt")

(provide (all-defined-out))

;; Această etapă este dedicată aplicațiilor 
;; arborelui de sufixe:
;; - găsirea unui șablon într-un text
;; - cel mai lung subșir comun a două texte
;; - găsirea unui subșir de lungime dată care se
;;   repetă în text
;; Conform convenției din etapele anterioare, un text
;; este întotdeauna reprezentat ca listă de caractere.
;; Rezultatele funcțiilor de mai jos sunt de asemenea
;; reprezentate ca liste de caractere.


; TODO 1
; Implementați funcția substring? care primește un text și
; un șablon nevid și întoarce true dacă șablonul apare în 
; text, respectiv false în caz contrar.
; Observație: ați implementat deja logica principală a
; acestei căutări în etapa 1, în funcția st-has-pattern?,
; care este un operator al tipului ST. Acum aveți toate
; uneltele necesare implementării operatorului corespunzător
; pentru tipul text (pentru că în etapa 2 ați implementat
; construcția arborelui de sufixe asociat unui text).
(define (substring? text pattern)
  (st-has-pattern? (text->cst text) pattern))


; TODO 2
; Implementați funcția longest-common-substring care primește
; două texte și determină cel mai lung subșir comun al
; acestora, folosind algoritmul următor:
; 1. Construiește arborele de sufixe ST1 pentru primul text.
; 2. Pentru fiecare sufix din al doilea text (de la cel mai
;    lung la cel mai scurt), găsește cea mai lungă potrivire 
;    cu sufixele din primul text, urmând căile relevante în ST1.
; 3. Rezultatul final este cel mai lung rezultat identificat
;    la pasul 2 (în caz de egalitate a lungimii, păstrăm
;    primul șir găsit).
; Folosiți named let pentru a parcurge sufixele.
; Observație: pentru sufixele din al doilea text nu dorim 
; marcajul de final $ pentru a nu crește artificial lungimea 
; șirului comun cu acest caracter.
; Hint: Revizitați funcția match-pattern-with-label (etapa 1).
(define (longest-common-substring text1 text2)
  (let ((st1 (text->cst text1)))
    (let iter-suffixes ((suffixes2 (get-suffixes text2))
                        (lng-cmn-suff null))
      (if (null? suffixes2)
          lng-cmn-suff
          (let ((current-lng-cmn-suff (lng-cmn-suffix st1 (car suffixes2))))
            (if (> (length current-lng-cmn-suff) (length lng-cmn-suff))
                (iter-suffixes (cdr suffixes2) current-lng-cmn-suff)
                (iter-suffixes (cdr suffixes2) lng-cmn-suff)))))))

(define (lng-cmn-suffix tree suff)
  (let lng-cmn-suff ((tree tree)
                     (suff suff)
                     (acc null))
    (let ((res (match-pattern-with-label tree suff)))
      (if (equal? res #t)
          (append acc (car (longest-common-prefix suff (get-branch-label (get-ch-branch tree (car suff))))))
          (if (equal? (car res) #f)
              (append acc (cadr res))
              (lng-cmn-suff (caddr res) (cadr res) (append acc (car res))))))))


; TODO 3
; Implementați funcția repeated-substring-of-given-length
; care primește un text și un număr natural len și
; parcurge arborele de sufixe al textului până găsește un
; subșir de lungime len care se repetă în text.
; Dacă acest subșir nu există, funcția întoarce false.
; Obs: din felul în care este construit arborele de sufixe
; (pe baza alfabetului sortat), rezultatul va fi primul 
; asemenea subșir din punct de vedere alfabetic.
; Ideea este următoarea: orice cale în arborele de sufixe
; compact care se termină cu un nod intern (un nod care 
; are copii, nu este o frunză) reprezintă un subșir care
; se repetă, pentru că orice asemenea cale reprezintă un
; prefix comun pentru două sau mai multe sufixe ale textului.
; Folosiți interfața definită în fișierul suffix-tree
; atunci când manipulați arborele.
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
  (let ((label (get-branch-label branch)))
    (if (st-empty? (get-branch-subtree branch))
        null
        (if (>= (length label) len)
            (take label len)
            (repeated-substring-in-st (get-branch-subtree branch) (- len (length label)) label)))))
