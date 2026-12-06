
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2061.81 | 2.34175 | 42.8552ms | 905 | 2560 | 245990 | 418.6 | 0.993377 | 1(Win) | true |
| Glaze | 1445.26 | 1.51354 | 65.0112ms | 905 | 4890 | 399485 | 597.176 | 4.23744 | 2(Loss) | true |
| simdjson (reflection) | 797.077 | 1.92502 | 114.841ms | 905 | 640 | 278065 | 1082.8 | 1.92018 | 3(Loss) | true |
| simdjson (ondemand) | 451.21 | 0.61782 | 199.071ms | 905 | 640 | 89380.6 | 1912.8 | 0.631313 | 4(Loss) | true |
