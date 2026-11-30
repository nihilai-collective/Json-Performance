
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 888.422 | 0.0944819 | 6983.73ms | 1834197 | 160 | 5.53695e+08 | 1.96892e+06 | 1.46353 | 2.78664 | 1(Win) | true |
| Jsonifier (two-stage) | 827.261 | 0.55598 | 7493.23ms | 1834197 | 30 | 4.14616e+09 | 2.11448e+06 | 0.55153 | 2.99256 | 2(Loss) | true |
| simdjson (reflection) | 720.432 | 0.12382 | 8244.21ms | 1834197 | 40 | 3.61531e+08 | 2.42802e+06 | 0.236619 | 3.43645 | 3(Loss) | true |
| Glaze | 689.688 | 0.398766 | 8891.26ms | 1834197 | 30 | 3.06863e+09 | 2.53626e+06 | 0.483592 | 3.58963 | 4(Loss) | true |
| simdjson (ondemand) | 584.805 | 0.0966917 | 10110.6ms | 1834197 | 40 | 3.34587e+08 | 2.99113e+06 | 0.270621 | 4.23341 | 5(Loss) | true |
