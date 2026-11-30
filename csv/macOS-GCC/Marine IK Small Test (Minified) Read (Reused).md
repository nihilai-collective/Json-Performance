
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 806.643 | 0.558197 | 741.443ms | 4604 | 320 | 295415 | 5443.2 | 0.561632 | 1(Win) | true |
| Jsonifier (two-stage) | 613.229 | 1.08938 | 879.684ms | 4604 | 640 | 3.89374e+06 | 7160 | 1.56605 | 2(Loss) | true |
| simdjson (reflection) | 595.529 | 0.586171 | 879.503ms | 4604 | 320 | 597672 | 7372.8 | 0.216544 | 3(Loss) | true |
| Glaze | 492.134 | 0.273692 | 1056.66ms | 4604 | 4890 | 2.91566e+06 | 8921.78 | 0.510147 | 4(Loss) | true |
| simdjson (ondemand) | 410.808 | 0.742396 | 1232.59ms | 4604 | 160 | 1.00736e+06 | 10688 | 0.238949 | 5(Loss) | true |
