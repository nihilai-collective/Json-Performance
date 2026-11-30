
----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2463.07 | 0.033654 | 195.094ms | 4918 | 160 | 65.7082 | 1904.2 | 0.0676594 | 0.990573 | 1(Win) | true |
| simdjson (reflection) | 1429.66 | 0.242434 | 338.883ms | 4918 | 2560 | 161935 | 3280.63 | 0.452187 | 1.71722 | 2(Loss) | true |
| Glaze | 1041.42 | 0.0785094 | 437.993ms | 4604 | 30 | 328.685 | 4216.07 | 0.0640818 | 2.3613 | 3(Loss) | true |
