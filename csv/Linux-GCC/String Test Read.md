
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1676.39 | 0.13744 | 245.424ms | 4215 | 40 | 434.438 | 2397.85 | 0.0118175 | 1.46004 | 1(Win) | true |
| Glaze | 1043.12 | 0.0954021 | 390.388ms | 4215 | 80 | 1081.26 | 3853.56 | 0.370035 | 2.35821 | 2(Loss) | true |
| simdjson (reflection) | 1039.14 | 0.0676613 | 395.649ms | 4215 | 80 | 548.049 | 3868.34 | 0.290301 | 2.36704 | 3(Loss) | true |
| simdjson (ondemand) | 761.297 | 0.108704 | 530.748ms | 4215 | 4890 | 161097 | 5280.12 | 0.120201 | 3.2364 | 4(Loss) | true |
