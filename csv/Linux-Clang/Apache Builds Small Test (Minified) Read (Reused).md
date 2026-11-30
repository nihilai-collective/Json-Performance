
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3177.1 | 0.0738646 | 89.9635ms | 2632 | 160 | 54.4881 | 790.05 | 0.161643 | 0.752325 | 1(Win) | true |
| Jsonifier (two-stage) | 2405.38 | 0.379193 | 112.648ms | 2632 | 40 | 626.307 | 1043.53 | 0.127135 | 1.00386 | 2(Loss) | true |
| Glaze | 2285.71 | 0.260468 | 118.938ms | 2632 | 4890 | 40008 | 1098.16 | 0.331445 | 1.05601 | 3(Loss) | true |
| simdjson (ondemand) | 1595.89 | 0.0820339 | 172.413ms | 2632 | 160 | 266.363 | 1572.84 | 0.194333 | 1.52237 | 4(Loss) | true |
