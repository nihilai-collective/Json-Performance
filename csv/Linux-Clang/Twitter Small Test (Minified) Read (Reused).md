
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2908.1 | 0.401371 | 839.092ms | 2889 | 2560 | 37017.6 | 947.412 | 0.189795 | 1.8109 | 5.31983 | 0.913811 | 0.00139105 | 9.85689e-05 | 2.89352e-05 | 1(Win) | true |
| Glaze | 2597.61 | 0.218029 | 850.33ms | 2889 | 4890 | 26150.7 | 1060.65 | 0.0119013 | 2.01601 | 8.16476 | 1.34995 | 0.000653278 | 6.7954e-05 | 1.53604e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2303.59 | 0.835789 | 863.162ms | 2889 | 640 | 63952.7 | 1196.03 | 0.0403841 | 2.25977 | 7.89997 | 1.14123 | 0.000937825 | 6.43605e-05 | 1.46028e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1057.54 | 0.151585 | 1006ms | 2889 | 4890 | 76264.7 | 2605.26 | 0.274435 | 4.85441 | 16.9841 | 2.7577 | 0.000785151 | 0.000172858 | 8.63582e-05 | 4(Loss) | true |
