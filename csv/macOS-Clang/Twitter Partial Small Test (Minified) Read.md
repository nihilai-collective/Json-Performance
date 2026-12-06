
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 4048.13 | 0.121292 | 71.0972ms | 2889 | 640 | 436.146 | 680.602 | 0.000229577 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4042.76 | 0.143293 | 71.0808ms | 2889 | 4890 | 4663.38 | 681.507 | 0.227165 | 1(Tie) | true |
| simdjson (ondemand) | 3571.25 | 0.0787269 | 80.2811ms | 2889 | 1280 | 472.184 | 771.485 | 0.00111394 | 3(Loss) | true |
| Glaze | 2233.43 | 0.137548 | 126.916ms | 2889 | 160 | 460.657 | 1233.6 | 0.104478 | 4(Loss) | true |
