
----
### Github Events Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 840.079 | 0.0770191 | 6033.85ms | 53331 | 2560 | 5.56617e+06 | 60542.4 | 0.0205599 | 2.94557 | 1(Win) | true |
| simdjson (ondemand) | 414.906 | 0.155705 | 6323.21ms | 53331 | 160 | 5.82886e+06 | 122583 | 0.0176901 | 5.96578 | 2(Loss) | true |
