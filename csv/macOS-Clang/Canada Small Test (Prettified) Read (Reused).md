
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1741.99 | 0.0286729 | 800.761ms | 11579 | 320 | 1057.17 | 6339.07 | 0.0118793 | 1(Win) | true |
| Jsonifier (two-stage) | 1615.99 | 0.0341933 | 840.138ms | 11579 | 160 | 873.51 | 6833.34 | 0.130322 | 2(Loss) | true |
| simdjson (ondemand) | 1183.4 | 0.0543566 | 1044.78ms | 11579 | 80 | 2058.15 | 9331.27 | 0.0439576 | 3(Loss) | true |
| Glaze | 1176.97 | 0.0999055 | 1047.48ms | 11579 | 2560 | 224920 | 9382.21 | 0.00218587 | 4(Loss) | true |
