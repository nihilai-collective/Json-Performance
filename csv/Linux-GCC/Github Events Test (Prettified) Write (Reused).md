
----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16588.8 | 0.0850547 | 1200.11ms | 78778 | 2560 | 37985.5 | 4528.88 | 0.106842 | 0.301338 | 0.839994 | 0.122839 | 2.54374e-05 | 1.32393e-05 | 7.50229e-06 | 1(Win) | true |
| Glaze | 5875.36 | 0.134399 | 2031.24ms | 78778 | 2560 | 756094 | 12787 | 0.299866 | 0.862271 | 2.80596 | 0.434093 | 6.91669e-05 | 1.74888e-05 | 9.36671e-06 | 2(Loss) | true |
| simdjson (reflection) | 621.863 | 0.154368 | 6562.08ms | 78778 | 1280 | 4.4519e+07 | 120812 | 0.122126 | 8.00881 | 29.3312 | 6.59734 | 0.0342448 | 0.00160934 | 0.000286882 | 3(Loss) | true |
