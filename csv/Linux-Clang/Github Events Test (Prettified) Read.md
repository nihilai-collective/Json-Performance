
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2196.79 | 0.132505 | 2925.47ms | 65103 | 2560 | 3.59028e+06 | 28262.6 | 0.0327796 | 1.12586 | 1(Win) | true |
| Jsonifier (two-stage) | 1792.64 | 0.0914331 | 3471.94ms | 65103 | 4890 | 4.90379e+06 | 34634.4 | 0.096043 | 1.37985 | 2(Loss) | true |
| Glaze | 1456.3 | 0.220082 | 4257.27ms | 65103 | 640 | 5.63443e+06 | 42633.4 | 0.123401 | 1.6989 | 3(Loss) | true |
| simdjson (ondemand) | 1096.72 | 0.186712 | 5609.6ms | 65103 | 2560 | 2.8602e+07 | 56611.6 | 0.0330667 | 2.25626 | 4(Loss) | true |
