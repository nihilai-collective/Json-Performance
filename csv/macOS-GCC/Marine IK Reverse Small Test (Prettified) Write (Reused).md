
----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9302.47 | 0.313275 | 261.033ms | 24893 | 4890 | 312549 | 2551.99 | 0.349581 | 1(Win) | true |
| Glaze | 3783.09 | 0.117982 | 626.167ms | 24579 | 4890 | 261320 | 6196.09 | 0.171207 | 2(Loss) | true |
| simdjson (reflection) | 323.495 | 0.0719406 | 7505.82ms | 24893 | 2560 | 7.13523e+06 | 73385.4 | 0.146409 | 3(Loss) | true |
