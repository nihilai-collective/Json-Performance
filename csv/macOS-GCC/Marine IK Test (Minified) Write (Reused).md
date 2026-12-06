
----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1693.53 | 0.165207 | 7521.37ms | 1922245 | 30 | 9.59429e+07 | 1.08247e+06 | 0.0827052 | 1(Win) | true |
| simdjson (reflection) | 1081.98 | 0.563652 | 5273.3ms | 1922245 | 80 | 7.29606e+09 | 1.69429e+06 | 1.56649 | 2(Loss) | true |
| Glaze | 746.792 | 2.01728 | 7510.25ms | 1833577 | 30 | 6.69348e+10 | 2.34153e+06 | 3.72686 | 3(Loss) | true |
