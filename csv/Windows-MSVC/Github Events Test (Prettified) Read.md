
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1167.66 | 0.205024 | 5322.15ms | 65103 | 4890 | 5.81151e+07 | 53172.4 | 0.0298503 | 2.60178 | 1(Win) | true |
| Glaze | 1157.57 | 0.183407 | 5365.5ms | 65103 | 4890 | 4.73207e+07 | 53635.9 | 0.183462 | 2.62447 | 2(Loss) | true |
| Jsonifier (two-stage) | 1112 | 0.172466 | 5594.17ms | 65103 | 4890 | 4.53432e+07 | 55833.9 | 0.031909 | 2.73199 | 3(Loss) | true |
| simdjson (ondemand) | 888.97 | 0.131557 | 6975.3ms | 65103 | 4890 | 4.12826e+07 | 69841.5 | 0.126451 | 3.41736 | 4(Loss) | true |
