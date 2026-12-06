
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13613.3 | 0.175806 | 8448.39ms | 2251027 | 40 | 3.07443e+06 | 157695 | 0.0179281 | 0.377163 | 1.723 | 0.110614 | 0.00210917 | 0.0248553 | 2.70987e-06 | 1(Win) | true |
| simdjson (stage-1) | 11545 | 0.0277996 | 9947.63ms | 2251027 | 160 | 427539 | 185947 | 0.0488745 | 0.445823 | 1.89627 | 0.0806455 | 0.00165135 | 0.0247771 | 7.27446e-07 | 2(Loss) | true |
