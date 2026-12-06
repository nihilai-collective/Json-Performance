
----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5707.85 | 0.0828254 | 252.3ms | 14795 | 30 | 125.757 | 2471.97 | 0.125249 | 0.42919 | 1(Win) | true |
| Glaze | 3234.3 | 0.15983 | 438.214ms | 14795 | 2560 | 124458 | 4362.49 | 0.0482773 | 0.760799 | 2(Loss) | true |
| simdjson (reflection) | 473.378 | 0.440438 | 2900.06ms | 14795 | 160 | 2.75743e+06 | 29806.2 | 0.745626 | 5.22546 | 3(Loss) | true |
