
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1574.74 | 0.159007 | 55.2661ms | 905 | 40 | 30.3788 | 548.075 | 0.144237 | 1.49815 | 1(Win) | true |
| Glaze | 1447.99 | 0.0954532 | 65.0162ms | 905 | 80 | 25.8962 | 596.05 | 0.020967 | 1.6317 | 2(Loss) | true |
| simdjson (ondemand) | 369.108 | 0.0662888 | 225.48ms | 905 | 40 | 96.1019 | 2338.28 | 0.104531 | 6.62782 | 3(Loss) | true |
