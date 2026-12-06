
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3697.19 | 0.171014 | 239.61ms | 7932 | 4890 | 59868.2 | 2046.03 | 0.06544 | 0.660825 | 1(Win) | true |
| Jsonifier (two-stage) | 3529.61 | 0.125403 | 219.246ms | 7932 | 30 | 216.695 | 2143.17 | 0.704832 | 0.692604 | 2(Loss) | true |
| Glaze | 2112.96 | 0.0645953 | 366.4ms | 7932 | 40 | 213.917 | 3580.07 | 0.0216523 | 1.1633 | 3(Loss) | true |
| simdjson (ondemand) | 993.779 | 0.241137 | 754.112ms | 7932 | 80 | 26952.7 | 7611.9 | 0.0833525 | 2.48248 | 4(Loss) | true |
