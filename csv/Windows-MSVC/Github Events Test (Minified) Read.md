
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1084.06 | 0.435021 | 4675.93ms | 53331 | 1280 | 5.33194e+07 | 46916.7 | 0.329456 | 2.80215 | 1(Win) | true |
| Glaze | 1031.05 | 0.227953 | 4969.02ms | 53331 | 320 | 4.04613e+06 | 49328.8 | 0.0633104 | 2.94657 | 2(Loss) | true |
| Jsonifier (two-stage) | 942.629 | 0.417389 | 5426.01ms | 53331 | 640 | 3.24594e+07 | 53955.9 | 0.107033 | 3.22296 | 3(Loss) | true |
| simdjson (ondemand) | 749.988 | 0.150648 | 6906.14ms | 53331 | 80 | 834962 | 67815 | 0.0737844 | 4.0508 | 4(Loss) | true |
