# VECTOR DATABASES

## Ingestion phase

ingest raw data -> generate embeddings -> store vectors -> vector indexing

## retrieval phase

user query -> generate embeddings -> do similarity search in the stored vectors  
-> post processing (results ranked by similarity score and metadata filters applied)  
-> top k results sent

## need?

for strucutured/ semi structured data, we use traditional databases which perform keyword based search  
for unstructured data, we need vector databases which perform semantic search

## vector

vector - one dimensional array of numebers where each number represents a feature of the object  
number of dimensions of a vector is equal to the number of features in the object

## cosine similarity

cosine similarity -  calculate the angle between two vectors and the angle gives the similarity  
1 - most similar (0 deg)  
-1 - least similar (180 deg)  
used in search engines, recommendation systems, RAG pipelines

## euclidean distance

euclidean distance - measures the straight line distance between two vectors  
used in GPS systems, robotics, physical distance calculations, spatial problems  
where actual distance matters more than similarity

## tokenization, sub word tokenization

raw data -> tokens by tokenization -> embedding model generates embeddings

## word canvas 3d is pretty cool

## types of embeddings

word embeddings - takes individual words at a time, lacks context
text embeddings - sends entire sentences or paragraphs at once
multimodel embeddings - can also add images 

## PCA

principal component analysis -  technique used to reduce the number of dimensions in data while keeping as much information as possible


# VECTOR DATABASE ARCHITECTURE

## write path

raw data -> embedding model generates vectors -> vectors and metadata stored -> index updated

## storage

vectors are stored with their original data or a reference to it, along with metadata

## index

vector index organizes vectors to make similarity search faster

## query path

user query -> embedding model generates query vector -> vector index finds similar vectors -> metadata filters applied -> top k results returned