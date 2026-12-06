
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 905.265 | 0.359314 | 565.346ms | 4604 | 640 | 194378 | 4850.2 | 0.00241608 | 2.71958 | 1(Win) | true |
| Jsonifier (two-stage) | 817.501 | 0.0665441 | 629.039ms | 4604 | 80 | 1021.89 | 5370.9 | 0.072096 | 3.01224 | 2(Loss) | true |
| Glaze | 765.113 | 0.0788107 | 660.962ms | 4604 | 40 | 818.182 | 5738.65 | 0.257108 | 3.22087 | 3(Loss) | true |
| simdjson (reflection) | 718.669 | 0.293797 | 695.921ms | 4604 | 320 | 103100 | 6109.52 | 0.182221 | 3.42967 | 4(Loss) | true |
| simdjson (ondemand) | 565.372 | 0.182103 | 865.987ms | 4604 | 1280 | 256004 | 7766.07 | 0.0565176 | 4.36368 | 5(Loss) | true |
