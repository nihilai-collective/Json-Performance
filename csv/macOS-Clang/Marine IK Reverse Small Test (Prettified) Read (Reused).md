
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2340.27 | 0.0572255 | 907.207ms | 18245 | 80 | 1448.19 | 7434.94 | 0.174377 | 1(Win) | true |
| Jsonifier | 2086.09 | 0.450321 | 995.422ms | 18245 | 640 | 902916 | 8340.87 | 0.149808 | 2(Loss) | true |
| Glaze | 1372.99 | 0.0787114 | 1429.4ms | 18245 | 2560 | 254722 | 12672.9 | 0.0616556 | 3(Loss) | true |
| simdjson (ondemand) | 1366.02 | 0.0703604 | 1439.45ms | 18245 | 30 | 2409.63 | 12737.6 | 0.466247 | 4(Loss) | true |
