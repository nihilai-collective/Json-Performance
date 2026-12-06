
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1509.86 | 0.863746 | 59.8655ms | 905 | 40 | 975.112 | 571.625 | 0.971589 | 1.55923 | 1(Win) | true |
| Glaze | 1287.83 | 0.0981426 | 73.2786ms | 905 | 640 | 276.87 | 670.178 | 1.93876 | 1.84306 | 2(Loss) | true |
| simdjson (ondemand) | 372.969 | 1.0799 | 207.327ms | 905 | 30 | 18734.4 | 2314.07 | 0.345461 | 6.55599 | 3(Loss) | true |
