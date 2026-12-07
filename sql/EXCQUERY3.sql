-- Liste os nomes dos departamentos, e caso existam, os nomes dos funcionarios.

SELECT D.nome AS departamento, F.nome AS funcionario
FROM DEPARTAMENTO D
LEFT JOIN TRABALHA T ON T.id_depto = D.id
LEFT JOIN FUNCIONARIO F ON F.id = T.id_funcionario;

-- Verifique se há departamentos sem funcionários.

SELECT EXISTS (
	SELECT 1
	FROM DEPARTAMENTO D
	WHERE D.id NOT EXISTS (SELECT T.id_depto FROM TRABALHA T)
);

-- Para cada departamento, calcule a idade média se seus funcionários.
 
SELECT D.nome, AVG(F.idade)
FROM DEPARTAMENTO D, TRABALHA T, FUNCIONARIO F
WHERE D.id = T.id_depto AND T.id_funcionario = F.id 
GROUP BY D.id ;

-- Lista os nomes dos gerentes que são mais velhos do que a idade média de seus funcionários.

SELECT DISTINCT(F.nome)
FROM FUNCIONARIO F, DEPARTAMENTO D
WHERE D.id_gerente = F.id AND F.idade > 
	(SELECT AVG(F.idade)
	FROM TRABALHA T, FUNCIONARIO F
	WHERE D.id = T.id_depto AND T.id_funcionario = F.id 
	GROUP BY D.id);

-- Liste o id dos gerentes que não trabalham no departamento que eles gerenciam.

SELECT D.id_gerente 
FROM DEPARTAMENTO D
WHERE D.id_gerente NOT IN 
(SELECT T.id_funcionario 
FROM TRABALHA T
WHERE T.id_depto = D.id);

-- Liste os nomes dos funcionários que estão em dois ou mais departamentos.

SELECT DISTINCT(F.nome)
FROM FUNCIONARIO F, TRABALHA t1, TRABALHA t2 
WHERE F.id = t1.id_funcionario AND F.id = t2.id_funcionario AND t1.id_depto != t2.id_depto;

-- Imprima os nomes e as idades de cada funcionário que trabalha em ambos os departamentos de Hardware e de Software.

SELECT F.nome, F.idade
FROM FUNCIONARIO F, 
(SELECT t1.id_funcionario as id_f
FROM TRABALHA t1, DEPARTAMENTO d1
WHERE d1.nome = 'Hardware' AND t1.id_depto = d1.id) A, 
(SELECT t1.id_funcionario as id_f
FROM TRABALHA t1, DEPARTAMENTO d1
WHERE d1.nome = 'Software' AND t1.id_depto = d1.id) B
WHERE F.id = A.id_f AND B.id_f = F.id;

-- Escreva a quantidade de funcionários integrais por departamento.

SELECT D.nome, COUNT(T.id_funcionario)  
FROM TRABALHA T, DEPARTAMENTO D
WHERE T.pct_tempo = 100 AND D.id = T.id_depto
GROUP BY T.id_depto;

-- Para cada departamento com mais do que 20 funcionários equivalentes a tempo integral
-- (isto é, onde a soma dos funcionários de tempo parcial e de tempo integral seja no mínimo
-- essa quantidade de funcionários de tempo integral), imprima o idDepto juntamente com o
-- número de funcionários que trabalham nesse departamento.

SELECT T.id_depto, COUNT(T.id_funcionario) AS total_funcionarios
FROM TRABALHA T
GROUP BY T.id_depto
HAVING SUM(T.pct_tempo) / 100.0 > 20;

-- Imprima o nome de cada funcionário cujo salário exceda o orçamento de TODOS os de-
-- mpartamentos em que ele ou ela trabalhe.

SELECT F.nome
FROM FUNCIONARIO F 
WHERE F.id IN (SELECT T.id_funcionario FROM TRABALHA T) AND
F.id NOT IN (SELECT F.id
	FROM FUNCIONARIO F
	LEFT JOIN TRABALHA T ON T.id_funcionario = F.id
	LEFT JOIN DEPARTAMENTO D ON D.id = T.id_depto
	WHERE F.salario <= D.orcamento);

-- Encontre os identificadores dos gerentes que administram APENAS os departamentos com
-- orçamentos maiores do que US$ 1 milhão.

SELECT DISTINCT(D.id_gerente)
FROM DEPARTAMENTO D
WHERE D.id_gerente NOT IN (
	SELECT D.id_gerente
	FROM DEPARTAMENTO D
	WHERE D.orcamento <= 1000000);

-- Liste cada porcentagem de tempo dos funcionários e a média salarial de cada uma.

SELECT T.pct_tempo, AVG(F.salario)
FROM FUNCIONARIO F, TRABALHA T
WHERE F.id = T.id_funcionario
GROUP BY T.pct_tempo;

-- Se um gerente administra mais do que um departamento, ele ou ela controla a soma
-- de todos os orçamentos desses departamentos. Encontre os idGerentes dos gerentes que
-- controlam mais do que $5 milhões.

SELECT DISTINCT(D.id_gerente)
FROM DEPARTAMENTO D
WHERE (SELECT SUM(D1.orcamento)
	FROM DEPARTAMENTO D1
	WHERE D.id_gerente = D1.id_gerente) > 5000000;

