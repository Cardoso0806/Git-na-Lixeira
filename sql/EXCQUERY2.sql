-- Encontre os nomes das aeronaves tais que TODOS os pilotos certificados para operá-lasganhem mais do que $80.000.
SELECT A.nomeAero 
FROM AERONAVE A
WHERE A.idAero NOT IN (SELECT c.idAero
	 FROM CERTIFICADO c, FUNCIONARIO f 
	 WHERE c.idFuncion = f.idFuncion AND f.salario <= 80000);
						

-- Para cada piloto que é certificado para mais do que três aeronaves, encontre o idFuncione a distLimite máxima das aeronaves para as quais ele ou ela é certificado

SELECT c.idFuncion, max(a.distLimite)
FROM CERTIFICADO c, AERONAVE a 
WHERE c.idAero AND a.idAero
GROUP BY c.idFuncion 
HAVING COUNT(*) > 3;

-- Encontre os nomes dos pilotos cujos salários são menores do que o preço da rota maisbarata de Los Angeles a Honolulu.

SELECT F.nomeFuncion 
FROM FUNCIONARIO F
WHERE F.salario < (SELECT MIN(V.preco) FROM VOO V
	WHERE V.origem = 'Los Angeles' AND V.destino = 'Honolulu');

-- Para todas as aeronaves com distLimite maior do que 1.000 milhas, encontre o nome daaeronave e o salário médio de todos os pilotos certificados para essa aeronave.

SELECT A.nome, AVG(F.salario)
FROM FUNCIONARIO F, CERTIFICADO C, (
	SELECT A.idAero as idAero, A.nomeAero as nome
	FROM AERONAVE A
	WHERE A.distLimite > 1000) A
WHERE C.idAero = A.idAero AND C.idFuncion = F.idFuncion 
GROUP BY A.idAero; 

-- Encontre os nomes dos pilotos certificados para alguma aeronave Boeing

SELECT F.nomeFuncion  
FROM FUNCIONARIO F, CERTIFICADO C, AERONAVE A
WHERE F.idFuncion = C.idFuncion AND C.idAero = A.idAero AND A.nomeAero LIKE 'Boeing%';

-- Encontre os idAeros de todas as aeronaves que podem ser usadas nas rotas de Los Angelesa Chicago.

SELECT A.idAero 
FROM AERONAVE A
WHERE A.distLimite >= (
	SELECT MAX(V.distancia)
	FROM VOO V
	WHERE V.origem = 'Los Angeles' 
	AND V.destino = 'Chicago');

-- Identifique as rotas que podem ser pilotadas por todo piloto que ganha mais do que $100.000.

SELECT V.origem, V.destino 
FROM VOO V, (SELECT F.idFuncion as idFuncion, MAX(A.distLimite) as max
	FROM AERONAVE A, CERTIFICADO C, FUNCIONARIO F
	WHERE F.salario > 100000 AND C.idFuncion = F.idFuncion AND A.idAero = C.idAero
	GROUP BY F.idFuncion) F
WHERE V.distancia <= F.max;

-- Imprima os nomeFuncions dos pilotos que podem operar aeronaves com distLimite maior do que 3.000 milhas, mas que não são certificados em nenhuma aeronave Boeing.

SELECT distinct(F.nomeFuncion)
FROM FUNCIONARIO F, CERTIFICADO C, AERONAVE A
WHERE F.idFuncion = C.idFuncion AND C.idAero = A.idAero AND A.distLimite > 3000 AND
F.idFuncion NOT IN (SELECT F.idFuncion
					FROM FUNCIONARIO F, CERTIFICADO C, AERONAVE A
					WHERE F.idFuncion = C.idFuncion AND C.idAero = A.idAero AND A.nomeAero LIKE 'Boeing%');

-- Um cliente deseja viajar de Madison a New York com no máximo UMA escala de vôo. 
-- Liste a escolha de horários de partida de Madison se o cliente quer chegar em New York antes de 18 h

SELECT V.partida
FROM VOO V
WHERE V.origem = 'Madison' AND V.destino = 'New York'  
	AND V.chegada < '2005-04-12 18:00:00'
UNION
SELECT V1.partida
FROM VOO V1, VOO V2
WHERE V1.origem = 'Madison'
	AND V1.destino = V2.origem
	AND V2.destino = 'New York'
	AND V2.partida > V1.chegada
	AND V2.chegada < '2005-04-12 18:00:00';

-- Imprima o nome e o salário de todo não piloto cujo salário é maior do que o salário médio dos pilotos.

SELECT F.nomeFuncion, F.salario 
FROM FUNCIONARIO F
WHERE F.idFuncion NOT IN (SELECT C.idFuncion FROM CERTIFICADO C) AND 
(SELECT AVG(F.salario) FROM FUNCIONARIO F) < F.salario; 

-- Imprima os nomes dos funcionários que são certificados APENAS em aeronaves com distância limite maior do que 1.000 milhas.

SELECT F.nomeFuncion 
FROM FUNCIONARIO F
WHERE F.idFuncion IN (SELECT C.idFuncion FROM CERTIFICADO C) AND 
 F.idFuncion NOT IN (SELECT distinct(C.idFuncion) 
		FROM CERTIFICADO C, AERONAVE A
		WHERE C.idAero = A.idAero AND A.distLimite <= 1000);

-- Imprima os nomes dos funcionários que são certificados apenas em aeronaves com distância limite maior do que 1.000 milhas, 
-- mas que sejam certificados para, no mínimo, duas aeronaves desse tipo.

SELECT F.nomeFuncion 
FROM FUNCIONARIO F, (SELECT C.idFuncion as idFuncion, count(A.idAero) as count
FROM CERTIFICADO C, AERONAVE A
WHERE C.idAero = A.idAero
GROUP BY C.idFuncion) T
WHERE F.idFuncion IN (SELECT C.idFuncion FROM CERTIFICADO C) AND 
F.idFuncion NOT IN (SELECT distinct(C.idFuncion) 
	FROM CERTIFICADO C, AERONAVE A
	WHERE C.idAero = A.idAero AND A.distLimite <= 1000) AND T.idFuncion = F.idFuncion AND T.count >= 2;

-- Imprima os nomes dos funcionários que são certificados apenas em aeronaves com distância limite maior do que 1.000 milhas e que são certificados em alguma aeronave Boeing

SELECT F.nomeFuncion 
FROM FUNCIONARIO F
WHERE F.idFuncion IN (SELECT C.idFuncion FROM CERTIFICADO C) AND 
F.idFuncion NOT IN (SELECT distinct(C.idFuncion) 
		FROM CERTIFICADO C, AERONAVE A
	 	WHERE C.idAero = A.idAero AND A.distLimite <= 1000) AND 
	 	F.idFuncion IN (SELECT F.idFuncion    
				FROM FUNCIONARIO F, CERTIFICADO C, AERONAVE A
				WHERE F.idFuncion = C.idFuncion AND C.idAero = A.idAero AND A.nomeAero LIKE 'Boeing%');




