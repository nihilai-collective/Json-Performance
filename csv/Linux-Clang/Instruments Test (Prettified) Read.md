
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3761.25 | 0.0764095 | 4692.3ms | 183677 | 4890 | 6.19227e+06 | 46571.8 | 0.0513078 | 0.657872 | 1(Win) | true |
| Jsonifier | 3697.9 | 0.249406 | 4718.36ms | 183677 | 640 | 8.93293e+06 | 47369.6 | 0.336898 | 0.669153 | 2(Loss) | true |
| Glaze | 2175.23 | 0.0406763 | 8034.61ms | 183677 | 4890 | 5.24675e+06 | 80528.5 | 0.18787 | 1.13784 | 3(Loss) | true |
| simdjson (ondemand) | 1086.54 | 0.0824736 | 8327.31ms | 183677 | 640 | 1.13143e+07 | 161217 | 0.097025 | 2.27832 | 4(Loss) | true |
