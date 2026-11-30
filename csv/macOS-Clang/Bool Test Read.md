
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze | 1087.11 | 0.820051 | 89.5284ms | 905 | 2560 | 108510 | 793.916 | 1.58025 | 1(Win) | true |
| Jsonifier | 982.141 | 0.422248 | 90.8455ms | 905 | 640 | 8811.78 | 878.769 | 0.367268 | 2(Loss) | true |
| simdjson (ondemand) | 266.893 | 0.22572 | 325.571ms | 905 | 4890 | 260538 | 3233.78 | 0.644238 | 3(Loss) | true |
