
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 870.165 | 0.0476195 | 648.78ms | 4604 | 160 | 923.755 | 5045.84 | 0.0404872 | 1(Win) | true |
| Jsonifier (two-stage) | 700.136 | 0.0794391 | 771.53ms | 4604 | 4890 | 121362 | 6271.24 | 0.000622014 | 2(Loss) | true |
| Glaze | 457.767 | 0.0895251 | 1106.81ms | 4604 | 30 | 2212.04 | 9591.6 | 0.0128601 | 3(Loss) | true |
| simdjson (ondemand) | 375.137 | 0.0719147 | 1317.63ms | 4604 | 40 | 2833.91 | 11704.3 | 0.0227785 | 4(Loss) | true |
