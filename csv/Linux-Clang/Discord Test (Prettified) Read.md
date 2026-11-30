
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2636.57 | 0.100513 | 3023.04ms | 83958 | 2560 | 2.38524e+06 | 30368.5 | 0.193086 | 0.938103 | 1(Win) | true |
| Jsonifier (two-stage) | 2580.91 | 0.0744902 | 3120.81ms | 83958 | 4890 | 2.61148e+06 | 31023.4 | 0.650014 | 0.95839 | 2(Loss) | true |
| Glaze | 1811.78 | 0.250653 | 4485.81ms | 83958 | 160 | 1.96326e+06 | 44193.3 | 0.279744 | 1.3656 | 3(Loss) | true |
| simdjson (ondemand) | 1162.44 | 0.0534167 | 6921.09ms | 83958 | 4890 | 6.61985e+06 | 68879.9 | 0.235001 | 2.12895 | 4(Loss) | true |
