
----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18053.8 | 0.225987 | 3865.43ms | 716365 | 320 | 2.34017e+06 | 37841.2 | 0.070302 | 0.137034 | 1(Win) | true |
| Glaze | 4106.43 | 0.392419 | 8440.37ms | 716365 | 160 | 6.81961e+07 | 166368 | 0.283474 | 0.602759 | 2(Loss) | true |
| simdjson (reflection) | 560.388 | 0.183718 | 7763.02ms | 716365 | 30 | 1.50492e+08 | 1.21912e+06 | 0.300392 | 4.41783 | 3(Loss) | true |
