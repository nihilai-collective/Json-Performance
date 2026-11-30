
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1580.76 | 0.0287225 | 5063.54ms | 83958 | 4890 | 1.03501e+06 | 50651.9 | 0.00449686 | 1.92156 | 1(Win) | true |
| Jsonifier (two-stage) | 1498.24 | 0.0325104 | 5338.66ms | 83958 | 4890 | 1.4761e+06 | 53441.8 | 0.156447 | 2.02765 | 2(Loss) | true |
| Glaze | 1455.15 | 0.0379939 | 5511.24ms | 83958 | 4890 | 2.1372e+06 | 55024.2 | 0.261921 | 2.0877 | 3(Loss) | true |
| simdjson (ondemand) | 1118.36 | 0.0661149 | 7148.1ms | 83958 | 4890 | 1.09565e+07 | 71594.9 | 0.0910524 | 2.71679 | 4(Loss) | true |
