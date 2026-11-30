
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 927.849 | 0.167963 | 7208.16ms | 2251027 | 30 | 4.53061e+08 | 2.31368e+06 | 0.00265083 | 5.38632 | 29.164 | 6.23684 | 0.0179425 | 0.0645941 | 0.00015972 | 1(Win) | true |
| Glaze | 846.563 | 0.237632 | 7894.64ms | 2251027 | 30 | 1.08936e+09 | 2.53584e+06 | 0.230149 | 5.92054 | 30.3115 | 5.64318 | 0.00977813 | 0.0634972 | 0.00232442 | 2(Loss) | true |
| simdjson (reflection) | 834.363 | 0.116886 | 7989.66ms | 2251027 | 80 | 7.23546e+08 | 2.57292e+06 | 0.0203405 | 5.95849 | 29.0646 | 5.33689 | 0.0106677 | 0.101592 | 0.00108357 | 3(Loss) | true |
| Jsonifier (two-stage) | 786.161 | 0.0911308 | 8494.83ms | 2251027 | 160 | 9.90806e+08 | 2.73067e+06 | 0.00647098 | 6.34194 | 31.6535 | 6.57436 | 0.023295 | 0.102596 | 0.00201854 | 4(Loss) | true |
| simdjson (ondemand) | 754.75 | 0.0970281 | 8780.13ms | 2251027 | 160 | 1.21862e+09 | 2.84431e+06 | 0.488638 | 6.63206 | 30.7464 | 5.8767 | 0.0145832 | 0.108987 | 0.0038182 | 5(Loss) | true |
