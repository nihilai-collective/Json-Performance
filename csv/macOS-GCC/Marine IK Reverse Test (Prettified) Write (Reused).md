
----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7543.62 | 0.635513 | 7897.54ms | 10018896 | 80 | 5.18345e+09 | 1.2666e+06 | 1.89181 | 1(Win) | true |
| Glaze | 3044.78 | 1.73448 | 9699.7ms | 9930228 | 30 | 8.73101e+10 | 3.11031e+06 | 2.91917 | 2(Loss) | true |
| simdjson (reflection) | 287.376 | 0.708336 | 10211.2ms | 10018896 | 30 | 1.66394e+12 | 3.32483e+07 | 3.2862 | 3(Loss) | true |
