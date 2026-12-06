
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 753.998 | 0.0985547 | 944.373ms | 1811 | 160 | 815.4 | 2290.59 | 0.0821969 | 6.954 | 35.6737 | 7.54666 | 0.00111472 | 6.55715e-05 | 1.38045e-05 | 1(Win) | true |
| simdjson (ondemand) | 437.412 | 0.0517085 | 1112.53ms | 1811 | 1280 | 5335.68 | 3948.46 | 0.13101 | 11.8167 | 58.2435 | 11.2082 | 0.00142877 | 8.75725e-05 | 1.72557e-05 | 2(Loss) | true |
