
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1381.27 | 0.288331 | 227.351ms | 3223 | 4890 | 201305 | 2225.26 | 0.502437 | 1(Win) | true |
| Glaze STATISTICAL TIE | 968.824 | 0.372845 | 322.752ms | 3223 | 1280 | 179101 | 3172.6 | 0.284486 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 968.519 | 0.484188 | 299.909ms | 3223 | 1280 | 302234 | 3173.6 | 0.544925 | 2(Tie) | true |
| simdjson (ondemand) | 855.729 | 0.307801 | 362.252ms | 3223 | 2560 | 312917 | 3591.9 | 0.269325 | 4(Loss) | true |
| simdjson (reflection) | 798.134 | 0.368159 | 379.618ms | 3223 | 2560 | 514612 | 3851.1 | 1.1159 | 5(Loss) | true |
