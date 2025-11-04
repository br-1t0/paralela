import numpy  as np    

########### INTERVALOS ESCOLHIDOS ############
#                                            #
# ESTATURA: 140-212 cm                       #
# PESO      44-112 kg                        #
#                                            #
########### INTERVALOS ESCOLHIDOS ############

dataset_estatura = np.around(np.random.normal(176,12,1000))  #argumentos (media, desvio padrão, quantidade)
dataset_peso = np.around(np.random.normal(78,11.3,1000),2)
dataset_final =[]
file = open("dataset2.txt","x")


for i in range(1000):
    dataset_final.append(f"{dataset_estatura[i]} {dataset_peso[i]} \n")
  


   
with open("dataset.txt", "w") as file:
    file.writelines(dataset_final)