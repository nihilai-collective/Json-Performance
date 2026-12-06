
----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2507.84 | 0.577264 | 191.851ms | 4918 | 1280 | 149189 | 1870.2 | 0.203601 | 1(Win) | true |
| simdjson (reflection) | 2090.28 | 0.291066 | 228.033ms | 4918 | 4890 | 208572 | 2243.8 | 0.120276 | 2(Loss) | true |
| Glaze | 1097.68 | 0.496139 | 461.665ms | 4604 | 40 | 15753.8 | 4000 | 0.160256 | 3(Loss) | true |
