
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2176.35 | 0.0500717 | 217.187ms | 4857 | 640 | 726.848 | 2128.33 | 0.169212 | 1(Win) | true |
| Jsonifier (two-stage) | 1413.51 | 0.754459 | 317.164ms | 4857 | 320 | 195596 | 3276.94 | 0.108025 | 2(Loss) | true |
| Glaze | 1369.61 | 0.179725 | 341.353ms | 4857 | 1280 | 47290.1 | 3381.98 | 0.0630113 | 3(Loss) | true |
| simdjson (ondemand) | 644.022 | 0.050369 | 725.916ms | 4857 | 320 | 4199.63 | 7192.29 | 0.146557 | 4(Loss) | true |
