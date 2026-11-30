
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1941.89 | 0.024242 | 322.262ms | 5094 | 640 | 235.388 | 2501.69 | 0.0309887 | 1(Win) | true |
| Jsonifier (two-stage) | 1462.2 | 0.0696939 | 405.685ms | 5094 | 80 | 428.927 | 3322.4 | 0.0157993 | 2(Loss) | true |
| Glaze | 1111.63 | 0.0903448 | 513.593ms | 5094 | 4890 | 76228.2 | 4370.19 | 0.322669 | 3(Loss) | true |
| simdjson (ondemand) | 671.793 | 0.273023 | 775.968ms | 5094 | 2560 | 997899 | 7231.42 | 0.172763 | 4(Loss) | true |
