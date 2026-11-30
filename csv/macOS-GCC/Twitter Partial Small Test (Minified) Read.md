
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3662.32 | 1.54312 | 80.4401ms | 2889 | 2560 | 345002 | 752.3 | 0.384004 | 1(Win) | true |
| Jsonifier (two-stage) | 3394.48 | 0.78347 | 85.4252ms | 2889 | 4890 | 197744 | 811.661 | 2.28876 | 2(Loss) | true |
| simdjson (reflection) | 3098.13 | 0.892822 | 90.5669ms | 2889 | 4890 | 308272 | 889.299 | 0.0448844 | 3(Loss) | true |
| simdjson (ondemand) | 2856.28 | 0.813566 | 97.6479ms | 2889 | 2560 | 157660 | 964.6 | 1.36612 | 4(Loss) | true |
| Glaze | 2189.77 | 1.43846 | 126.959ms | 2889 | 2560 | 838560 | 1258.2 | 0.678876 | 5(Loss) | true |
