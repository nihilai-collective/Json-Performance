
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2953.59 | 0.089422 | 111.234ms | 2889 | 640 | 445.312 | 932.82 | 0.013231 | 1(Win) | true |
| Jsonifier (two-stage) | 2265.82 | 0.0859358 | 140.019ms | 2889 | 320 | 349.416 | 1215.97 | 0.0179865 | 2(Loss) | true |
| Glaze | 2206.96 | 0.058294 | 141.438ms | 2889 | 1280 | 677.899 | 1248.4 | 0.0748392 | 3(Loss) | true |
| simdjson (ondemand) | 893.669 | 0.173656 | 323.788ms | 2889 | 2560 | 73377.2 | 3082.98 | 0.0994726 | 4(Loss) | true |
