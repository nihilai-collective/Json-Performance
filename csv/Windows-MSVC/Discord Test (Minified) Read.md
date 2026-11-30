
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1404.2 | 0.0362545 | 3826.2ms | 56369 | 4890 | 942007 | 38283.5 | 0.0189285 | 2.16313 | 1(Win) | true |
| Glaze | 1149.26 | 0.0683943 | 4681.17ms | 56369 | 1280 | 1.31006e+06 | 46775.8 | 0.233705 | 2.64317 | 2(Loss) | true |
| Jsonifier (two-stage) | 1047.69 | 0.0611963 | 5134.66ms | 56369 | 2560 | 2.52411e+06 | 51310.9 | 0.0177412 | 2.89969 | 3(Loss) | true |
| simdjson (ondemand) | 772.18 | 0.0249021 | 7034.9ms | 56369 | 4890 | 1.46968e+06 | 69618 | 0.139562 | 3.9347 | 4(Loss) | true |
