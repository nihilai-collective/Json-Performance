
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2740.81 | 0.145458 | 8697.74ms | 7351818 | 160 | 2.21528e+09 | 2.55809e+06 | 0.0226138 | 0.903326 | 1(Win) | true |
| Jsonifier | 2692.59 | 0.0807514 | 8885.24ms | 7351818 | 80 | 3.53703e+08 | 2.6039e+06 | 0.0673405 | 0.919505 | 2(Loss) | true |
| simdjson (ondemand) | 2379.8 | 0.0623324 | 10027.2ms | 7351818 | 40 | 1.34895e+08 | 2.94614e+06 | 0.260202 | 1.04036 | 3(Loss) | true |
| Glaze | 2219.82 | 0.0810771 | 5162.89ms | 7351818 | 30 | 1.96731e+08 | 3.15848e+06 | 0.0029412 | 1.11534 | 4(Loss) | true |
