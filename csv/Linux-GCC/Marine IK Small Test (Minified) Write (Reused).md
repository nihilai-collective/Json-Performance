
----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2068.07 | 0.0448929 | 232.21ms | 4918 | 80 | 82.9266 | 2267.9 | 0.078205 | 1.18352 | 1(Win) | true |
| simdjson (reflection) | 1506.46 | 0.050715 | 330.521ms | 4918 | 30 | 74.792 | 3113.37 | 0.0738205 | 1.62932 | 2(Loss) | true |
| Glaze | 1092.22 | 0.0628552 | 401.35ms | 4604 | 40 | 255.385 | 4020 | 0.0927828 | 2.25127 | 3(Loss) | true |
