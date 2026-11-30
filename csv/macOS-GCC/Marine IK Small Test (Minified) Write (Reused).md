
----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2310.88 | 1.04252 | 187.211ms | 4918 | 320 | 143264 | 2029.6 | 0.914877 | 1(Win) | true |
| simdjson (reflection) | 1964.72 | 2.27947 | 262.35ms | 4918 | 80 | 236884 | 2387.2 | 1.63488 | 2(Loss) | true |
| Glaze | 1104.75 | 0.537142 | 422.521ms | 4604 | 80 | 36459.6 | 3974.4 | 0 | 3(Loss) | true |
