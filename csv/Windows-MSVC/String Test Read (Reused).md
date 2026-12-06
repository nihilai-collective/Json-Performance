
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1003.26 | 0.204952 | 509.954ms | 4215 | 30 | 2022.99 | 4006.67 | 0.417711 | 2.44784 | 1(Win) | true |
| Glaze | 716.89 | 0.281637 | 674.662ms | 4215 | 1280 | 319213 | 5607.19 | 0.142319 | 3.43536 | 2(Loss) | true |
| simdjson (ondemand) | 476.202 | 0.45415 | 981.995ms | 4215 | 160 | 235143 | 8441.25 | 0.0148104 | 5.18145 | 3(Loss) | true |
