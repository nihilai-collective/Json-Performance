
----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 33327.5 | 0.0542528 | 652.367ms | 213963 | 30 | 331.007 | 6122.6 | 0.000544434 | 0.073974 | 1(Win) | true |
| Glaze | 4030.11 | 0.0725714 | 5118.07ms | 213963 | 2560 | 3.45632e+06 | 50631.7 | 0.47927 | 0.613997 | 2(Loss) | true |
| simdjson (reflection) | 497.653 | 0.145071 | 5270.24ms | 213963 | 160 | 5.66117e+07 | 410027 | 0.0689484 | 4.97443 | 3(Loss) | true |
