
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1680.25 | 0.151118 | 9524.23ms | 5373214 | 30 | 6.37203e+08 | 3.04973e+06 | 0.0916024 | 1.4735 | 1(Win) | true |
| Jsonifier | 1653.09 | 0.0967741 | 9828.98ms | 5373214 | 40 | 3.59959e+08 | 3.09983e+06 | 0.265185 | 1.49771 | 2(Loss) | true |
| simdjson (ondemand) | 1611.89 | 0.0788117 | 9949.66ms | 5373214 | 30 | 1.88321e+08 | 3.17906e+06 | 0.130698 | 1.53598 | 3(Loss) | true |
| Glaze | 1433.29 | 0.538759 | 5413.68ms | 5373214 | 30 | 1.11304e+10 | 3.57519e+06 | 0.250181 | 1.72727 | 4(Loss) | true |
