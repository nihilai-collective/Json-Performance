
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 600.52 | 0.0622969 | 871.011ms | 905 | 2560 | 2052.18 | 1437.21 | 0.0531889 | 8.79479 | 37.3039 | 6.70055 | 0.00451873 | 0.000102296 | 1.5107e-05 | 1(Win) | true |
| simdjson (ondemand) | 495.426 | 0.0741737 | 890.279ms | 905 | 1280 | 2137.22 | 1742.09 | 0.0310877 | 10.5225 | 50.5039 | 9.81437 | 0.0363225 | 0.000103591 | 1.38122e-05 | 2(Loss) | true |
