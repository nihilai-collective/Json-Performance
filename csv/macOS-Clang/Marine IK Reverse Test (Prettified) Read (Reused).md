
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2174.94 | 0.0771318 | 5389.24ms | 7351818 | 40 | 2.47299e+08 | 3.22364e+06 | 0.0128665 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2155.93 | 0.700744 | 5485.08ms | 7351818 | 30 | 1.55797e+10 | 3.25207e+06 | 3.6218 | 1(Tie) | true |
| Glaze | 1660.47 | 0.0471732 | 6974.48ms | 7351818 | 80 | 3.17402e+08 | 4.22245e+06 | 0.0565866 | 3(Loss) | true |
| simdjson (ondemand) | 1523.59 | 0.284742 | 7461.86ms | 7351818 | 40 | 6.86775e+09 | 4.60179e+06 | 0.0363571 | 4(Loss) | true |
