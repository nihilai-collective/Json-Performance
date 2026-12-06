
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3799.63 | 0.149095 | 263.226ms | 9378 | 30 | 369.476 | 2353.8 | 0.0836227 | 0.644679 | 1(Win) | true |
| Jsonifier | 3617.3 | 0.151482 | 267.809ms | 9378 | 4890 | 68593.1 | 2472.44 | 0.0207748 | 0.677341 | 2(Loss) | true |
| Glaze | 2752.08 | 0.0826258 | 350.481ms | 9378 | 40 | 288.397 | 3249.75 | 0.195782 | 0.892234 | 3(Loss) | true |
| simdjson (ondemand) | 2182.01 | 0.0811185 | 427.585ms | 9378 | 80 | 884.379 | 4098.77 | 0.0109801 | 1.12709 | 4(Loss) | true |
