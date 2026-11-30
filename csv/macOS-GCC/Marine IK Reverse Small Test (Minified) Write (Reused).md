
----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2890.17 | 1.51772 | 175.806ms | 4918 | 640 | 388234 | 1622.8 | 1.14522 | 1(Win) | true |
| simdjson (reflection) | 2109.84 | 0.405679 | 226.341ms | 4918 | 2560 | 208202 | 2223 | 0 | 2(Loss) | true |
| Glaze | 1158.99 | 0.373521 | 381.465ms | 4604 | 1280 | 256302 | 3788.4 | 0.0211216 | 3(Loss) | true |
