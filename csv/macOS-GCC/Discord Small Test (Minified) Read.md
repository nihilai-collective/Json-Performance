
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1814.76 | 0.79206 | 261.633ms | 4857 | 640 | 261573 | 2552.4 | 0.10958 | 1(Win) | true |
| Jsonifier (two-stage) | 1481.18 | 0.195056 | 316.919ms | 4857 | 4890 | 181948 | 3127.23 | 0.145101 | 2(Loss) | true |
| Glaze | 1322.67 | 0.641291 | 355.694ms | 4857 | 640 | 322792 | 3502 | 0.0114207 | 3(Loss) | true |
| simdjson (reflection) | 1087.32 | 0.349916 | 430.176ms | 4857 | 1280 | 284417 | 4260 | 0.121917 | 4(Loss) | true |
| simdjson (ondemand) | 980 | 0.163373 | 484.506ms | 4857 | 4890 | 291578 | 4726.52 | 0.408261 | 5(Loss) | true |
