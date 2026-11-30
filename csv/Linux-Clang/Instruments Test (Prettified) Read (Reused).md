
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4071.17 | 0.058188 | 5252.19ms | 183677 | 2560 | 1.60464e+06 | 43026.4 | 0.228921 | 1.2388 | 6.04556 | 1.21043 | 0.0014745 | 6.1504e-06 | 2.89656e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 3270.45 | 0.0510889 | 6289.67ms | 183677 | 4890 | 3.66149e+06 | 53560.9 | 0.0993416 | 1.54074 | 7.40694 | 1.19825 | 0.0015503 | 1.67928e-05 | 1.10679e-05 | 2(Loss) | true |
| Glaze | 2762.41 | 0.0972059 | 7270.62ms | 183677 | 2560 | 9.72655e+06 | 63411.3 | 0.0535821 | 1.8201 | 8.79886 | 1.62813 | 0.00298013 | 1.81003e-05 | 1.2488e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1219.65 | 0.0858445 | 7887.88ms | 183677 | 1280 | 1.94569e+07 | 143621 | 0.195402 | 4.09553 | 18.3733 | 2.53785 | 0.00200401 | 2.5061e-05 | 1.45466e-05 | 4(Loss) | true |
