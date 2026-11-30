
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1842.8 | 1.38134 | 6322.87ms | 7351818 | 30 | 8.28622e+10 | 3.80466e+06 | 1.5208 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | 1779.68 | 1.62935 | 6261.79ms | 7351818 | 40 | 1.64813e+11 | 3.9396e+06 | 7.95189 | -(Tie) | false |
| Glaze | 1347.99 | 1.28595 | 8428.11ms | 7351818 | 40 | 1.78946e+11 | 5.20126e+06 | 0.117155 | 3(Loss) | true |
| simdjson (ondemand) | 1219.71 | 0.650668 | 9307.58ms | 7351818 | 80 | 1.11914e+11 | 5.74828e+06 | 4.40808 | 4(Loss) | true |
