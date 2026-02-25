(define (jumping-sum lst)
  (let loop ((i 0) (currlst lst) (res 0))
       (cond 
      ((or (= i 3) (null? currlst)) res)  
      ((null? (cdr currlst)) (+ res (car currlst))) 
      (#t (loop (+ i 1) (cddr currlst) (+ res (car currlst))))))
)

(display (jumping-sum '(1 2 3 4 5 6 7 8)))
(newline)

(define (jumping-sum1 lst)
  (let loop1 ((l lst) (max-sum 0)) 
    (if (null? l) 
        max-sum 
        (let loop2 ((i 0) (cl l) (res 0))  
          (cond 
            ((or (= i 3) (null? cl)) (loop1 (cdr l) (max max-sum res)))  
            ((null? (cdr cl)) (loop1 (cdr l) (max max-sum (+ res (car cl)))))  
            (#t (loop2 (+ i 1) (cddr cl) (+ res (car cl))))
		  )
		)
	)
  )
) 


(display (jumping-sum1 '(1 2 3 4 5 6 7 8)))
(newline)

