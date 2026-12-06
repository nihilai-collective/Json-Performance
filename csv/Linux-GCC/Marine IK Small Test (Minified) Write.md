
----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2085.42 | 0.130714 | 232.84ms | 4918 | 30 | 259.275 | 2249.03 | 0.103856 | 1.17292 | 1(Win) | true |
| simdjson (reflection) | 1496.37 | 0.0312121 | 316.533ms | 4918 | 80 | 76.5665 | 3134.38 | 0.170397 | 1.64045 | 2(Loss) | true |
| Glaze | 1034.35 | 0.0853304 | 432.257ms | 4604 | 40 | 524.81 | 4244.9 | 0.238931 | 2.37803 | 3(Loss) | true |
