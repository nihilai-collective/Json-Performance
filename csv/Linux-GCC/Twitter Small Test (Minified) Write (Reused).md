
----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13654.2 | 0.297882 | 23.3607ms | 2963 | 80 | 30.4025 | 206.95 | 0.0482975 | 0.157699 | 1(Win) | true |
| simdjson (reflection) | 10249.7 | 0.0949744 | 30.485ms | 2963 | 640 | 43.8766 | 275.689 | 0.184537 | 0.217663 | 2(Loss) | true |
| Glaze | 5386.03 | 0.0704439 | 54.9338ms | 2963 | 640 | 87.4164 | 524.642 | 0.0324731 | 0.43531 | 3(Loss) | true |
