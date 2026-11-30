
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2221.4 | 0.416654 | 919.468ms | 18245 | 320 | 340828 | 7832.8 | 0.699797 | 1(Win) | true |
| Jsonifier | 2086.51 | 1.55784 | 935.805ms | 18245 | 80 | 1.35017e+06 | 8339.2 | 1.95618 | 2(Loss) | true |
| simdjson (reflection) | 1887.27 | 0.245713 | 1083.98ms | 18245 | 4890 | 2.5095e+06 | 9219.56 | 1.7073 | 3(Loss) | true |
| simdjson (ondemand) | 1445.69 | 0.309194 | 1352.34ms | 18245 | 1280 | 1.77258e+06 | 12035.6 | 0.374147 | 4(Loss) | true |
| Glaze | 1190.27 | 0.683159 | 1605.54ms | 18245 | 1280 | 1.2766e+07 | 14618.4 | 0.54969 | 5(Loss) | true |
