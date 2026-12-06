
----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7829.24 | 0.621799 | 311.643ms | 24893 | 1280 | 455015 | 3032.2 | 0.817928 | 1(Win) | true |
| Glaze | 3839.16 | 0.433867 | 720.93ms | 24579 | 160 | 112277 | 6105.6 | 0.521376 | 2(Loss) | true |
| simdjson (reflection) | 323.729 | 0.0793921 | 7476.51ms | 24893 | 1280 | 4.33867e+06 | 73332.4 | 0.0343523 | 3(Loss) | true |
