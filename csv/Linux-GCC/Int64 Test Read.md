
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1745.01 | 0.107818 | 71.5112ms | 1313 | 40 | 23.9429 | 717.575 | 0.112775 | 1.36335 | 1(Win) | true |
| simdjson (reflection) | 1033.08 | 0.0810835 | 124.372ms | 1313 | 40 | 38.6353 | 1212.08 | 0.0199422 | 2.34638 | 2(Loss) | true |
| Glaze | 952.233 | 0.0342951 | 134.215ms | 1313 | 160 | 32.5407 | 1314.99 | 0.0570023 | 2.54842 | 3(Loss) | true |
| simdjson (ondemand) | 352.844 | 0.0843379 | 360.636ms | 1313 | 40 | 358.318 | 3548.8 | 0.0874298 | 6.96521 | 4(Loss) | true |
