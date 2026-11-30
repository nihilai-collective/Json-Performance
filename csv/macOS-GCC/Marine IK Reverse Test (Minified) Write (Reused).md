
----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1711.01 | 1.67906 | 6941.74ms | 1922245 | 30 | 9.70876e+09 | 1.07141e+06 | 2.51939 | 1(Win) | true |
| simdjson (reflection) | 1215.94 | 0.960528 | 9691.56ms | 1922245 | 80 | 1.67767e+10 | 1.50764e+06 | 0.25706 | 2(Loss) | true |
| Glaze | 875.991 | 1.23892 | 6399.19ms | 1833577 | 80 | 4.89303e+10 | 1.99618e+06 | 1.97894 | 3(Loss) | true |
