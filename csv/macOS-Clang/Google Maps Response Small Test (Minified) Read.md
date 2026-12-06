
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1749.53 | 0.180558 | 244.402ms | 4390 | 30 | 560.069 | 2393 | 0.0570784 | 1(Win) | true |
| Jsonifier (two-stage) | 1362.78 | 0.0547173 | 314.158ms | 4390 | 160 | 452.115 | 3072.13 | 0.143632 | 2(Loss) | true |
| Glaze | 1007.46 | 0.129365 | 424.29ms | 4390 | 80 | 2312.06 | 4155.64 | 0.513678 | 3(Loss) | true |
| simdjson (ondemand) | 814.591 | 0.134719 | 522.956ms | 4390 | 40 | 1917.64 | 5139.55 | 0.0139461 | 4(Loss) | true |
