
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1773.71 | 0.117975 | 236.269ms | 4390 | 80 | 620.339 | 2360.38 | 0.00105916 | 1(Win) | true |
| Jsonifier (two-stage) | 1373.93 | 0.126332 | 309.985ms | 4390 | 30 | 444.579 | 3047.2 | 0.0437752 | 2(Loss) | true |
| Glaze | 998.586 | 0.129566 | 422.663ms | 4390 | 1280 | 37770.1 | 4192.56 | 0.0609526 | 3(Loss) | true |
| simdjson (ondemand) | 822.088 | 0.0680475 | 525.189ms | 4390 | 160 | 1921.49 | 5092.68 | 0.123187 | 4(Loss) | true |
