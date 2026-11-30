
----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2221.25 | 0.647301 | 191.124ms | 4918 | 2560 | 478228 | 2111.5 | 0.344535 | 1(Win) | true |
| simdjson (reflection) | 1964.72 | 2.37333 | 261.041ms | 4918 | 80 | 256793 | 2387.2 | 0.539084 | 2(Loss) | true |
| Glaze | 1097.68 | 0.496139 | 456.188ms | 4604 | 40 | 15753.8 | 4000 | 0.160256 | 3(Loss) | true |
