
----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2083.64 | 0.0287476 | 228.208ms | 4918 | 320 | 133.995 | 2250.95 | 0.0609093 | 1.17432 | 1(Win) | true |
| simdjson (reflection) | 1491.29 | 0.0552723 | 325.207ms | 4918 | 30 | 90.654 | 3145.03 | 0.113535 | 1.64711 | 2(Loss) | true |
| Glaze | 1033.99 | 0.14968 | 425.247ms | 4604 | 30 | 1211.97 | 4246.4 | 0.0699119 | 2.37841 | 3(Loss) | true |
