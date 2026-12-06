
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1131.96 | 0.104139 | 467.256ms | 4604 | 40 | 652.676 | 3878.88 | 0.0590458 | 2.17221 | 1(Win) | true |
| Jsonifier (two-stage) | 952.165 | 0.0597557 | 540.886ms | 4604 | 80 | 607.428 | 4611.3 | 0.219628 | 2.58424 | 2(Loss) | true |
| Glaze | 773.955 | 0.122787 | 646.24ms | 4604 | 4890 | 237274 | 5673.09 | 0.081249 | 3.18388 | 3(Loss) | true |
| simdjson (reflection) | 742.183 | 0.161129 | 667.081ms | 4604 | 40 | 3634.61 | 5915.95 | 0.21655 | 3.32168 | 4(Loss) | true |
| simdjson (ondemand) | 549.812 | 0.132756 | 889.765ms | 4604 | 2560 | 287734 | 7985.84 | 0.0998954 | 4.48818 | 5(Loss) | true |
