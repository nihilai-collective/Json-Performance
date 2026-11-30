
----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11883.6 | 3.62941 | 23.66ms | 2866 | 2560 | 178389 | 230 | 4.64058 | 1(Win) | true |
| Glaze | 2650.47 | 0.553252 | 107.296ms | 2866 | 4890 | 159170 | 1031.22 | 0.0654579 | 2(Loss) | true |
| simdjson (reflection) | 363.423 | 0.604481 | 763.278ms | 2866 | 320 | 661369 | 7520.8 | 1.02127 | 3(Loss) | true |
