
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2612.8 | 0.052558 | 261.464ms | 6701 | 320 | 528.804 | 2445.87 | 0.0196799 | 1(Win) | true |
| Jsonifier (two-stage) | 2390.06 | 0.0350269 | 284.282ms | 6701 | 320 | 280.681 | 2673.81 | 0.0251217 | 2(Loss) | true |
| Glaze | 2140.81 | 0.0948868 | 318.575ms | 6701 | 320 | 2567.36 | 2985.12 | 0.137852 | 3(Loss) | true |
| simdjson (ondemand) | 988.152 | 0.0854037 | 667.997ms | 6701 | 160 | 4880.96 | 6467.19 | 0.161749 | 4(Loss) | true |
