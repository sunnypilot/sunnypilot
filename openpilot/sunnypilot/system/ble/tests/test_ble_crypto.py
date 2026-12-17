"""
Copyright (c) 2021-, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import unittest
from unittest import mock

from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import ec, rsa
from cryptography.hazmat.primitives.asymmetric.x25519 import X25519PrivateKey
from cryptography.hazmat.primitives.ciphers.aead import ChaCha20Poly1305

from openpilot.sunnypilot.system.ble import cpace, link, noise

LINK = 0x1234
SID = bytes(range(24))

# draft-irtf-cfrg-cpace-21 appendix B.1
CPACE_CI = bytes.fromhex("0b415f696e69746961746f720b425f726573706f6e646572")
CPACE_SID = bytes.fromhex("7e4b4791d6a8ef019b936c79fb7f2c57")
CPACE_YA_SCALAR = bytes.fromhex("21b4f4bd9e64ed355c3eb676a28ebedaf6d8f17bdc365995b319097153044080")
CPACE_YB_SCALAR = bytes.fromhex("848b0779ff415f0af4ea14df9dd1d3c29ac41d836c7808896c4eba19c51ac40a")
CPACE_G = "d04bf6d41f6a289632a2e929fa29bebd51092512a7829fdde7d314b62f05a73f"
CPACE_YA = "1d13c89278cdadd826f6d8d7f887701430f8380ddc17611cdd6dc989ce0c9f32"
CPACE_YB = "248cccf6d5cdc3646f0ad593f9e6cef4e69d4945f8372e623512ecea32185623"
CPACE_ISK = "6e19b875f7a561d6b3ca3dbb9ef42ac55de3e717881018204b8922b4d5e53bb2aa82c300bea7b65d2b671da71922ddf6472301b79bc270adfa8bf413285f2263"

# cacophony vectors, KK 25519 ChaChaPoly SHA256
NOISE = {
  "prologue": "4a6f686e2047616c74",
  "init_static": "e61ef9919cde45dd5f82166404bd08e38bceb5dfdfded0a34c8df7ed542214d1",
  "init_ephemeral": "893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a",
  "init_remote_static": "31e0303fd6418d2f8c0e78b91f22e8caed0fbe48656dcf4767e4834f701b8f62",
  "resp_static": "4a3acbfdb163dec651dfa3194dece676d437029c62a408b4c5ea9114246e4893",
  "resp_ephemeral": "bbdb4cdbd309f1a1f2e1456967fe288cadd6f712d65dc7b7793d5e63da6b375b",
  "resp_remote_static": "6bc3822a2aa7f4e6981d6538692b3cdf3e6df9eea6ed269eb41d93c22757b75a",
  "handshake_hash": "24c6b51ecb76277140ca018b5985bc9f03de321dae2d34dcae433dafef0131d9",
}
NOISE_MESSAGES = [
    ("4c756477696720766f6e204d69736573",
     "ca35def5ae56cec33dc2036731ab14896bc4c75dbb07a61f879f8e3afa4c79440177015efc1fe7a37c629af7120a9627" +
     "4e6ab7afcc9261901d0e09ae32a5bb96"),
    ("4d757272617920526f746862617264",
     "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f144808843b274d3429adc47ca093ba63ef90f8da8" +
     "9fda108db471dccfa4894aa7b00003"),
    ("462e20412e20486179656b", "966b05bc69ec01b8454d3160a214e6f24a3d884eb31ec2408af63f"),
    ("4361726c204d656e676572", "0ad887fba4f611bbb4afe44ba3556b8164332ca7d5934634d63d80"),
]


def priv(hex_key: str) -> X25519PrivateKey:
  return X25519PrivateKey.from_private_bytes(bytes.fromhex(hex_key))


def pub(key: X25519PrivateKey) -> bytes:
  return key.public_key().public_bytes_raw()


class TestCpace(unittest.TestCase):
  def test_draft_vector(self):
    with mock.patch.object(cpace, "CI", CPACE_CI):
      self.assertEqual(cpace.generator(b"Password", CPACE_CI, CPACE_SID).hex(), CPACE_G)
      a = cpace.Cpace(True, b"Password", CPACE_SID, b"ADa", b"ADb", scalar=CPACE_YA_SCALAR)
      b = cpace.Cpace(False, b"Password", CPACE_SID, b"ADa", b"ADb", scalar=CPACE_YB_SCALAR)
      self.assertEqual((a.public.hex(), b.public.hex()), (CPACE_YA, CPACE_YB))
      self.assertEqual(a.isk(b.public).hex(), CPACE_ISK)
      self.assertEqual(b.isk(a.public).hex(), CPACE_ISK)

  def test_wrong_code_fails_confirmation(self):
    a = cpace.Cpace(True, b"12345678", SID, b"\x01", b"\x02")
    b = cpace.Cpace(False, b"12345679", SID, b"\x01", b"\x02")
    self.assertFalse(b.check(b.isk(a.public), a.public, a.tag(a.isk(b.public))))

  def test_low_order_point_aborts(self):
    a = cpace.Cpace(True, b"12345678", SID, b"\x01", b"\x02")
    for bad in (bytes(32), b"\x01" + bytes(31), bytes(31)):
      with self.assertRaises(cpace.CpaceError):
        a.isk(bad)


class TestNoiseKK(unittest.TestCase):
  def test_cacophony_vector(self):
    v = NOISE
    prologue = bytes.fromhex(v["prologue"])
    ini = noise.KKHandshake(True, priv(v["init_static"]), bytes.fromhex(v["init_remote_static"]), e=priv(v["init_ephemeral"]), prologue=prologue)
    res = noise.KKHandshake(False, priv(v["resp_static"]), bytes.fromhex(v["resp_remote_static"]), e=priv(v["resp_ephemeral"]), prologue=prologue)
    (p0, c0), (p1, c1) = NOISE_MESSAGES[:2]
    self.assertEqual(ini.write(bytes.fromhex(p0)).hex(), c0)
    self.assertEqual(res.read(bytes.fromhex(c0)).hex(), p0)
    self.assertEqual(res.write(bytes.fromhex(p1)).hex(), c1)
    self.assertEqual(ini.read(bytes.fromhex(c1)).hex(), p1)
    self.assertEqual(ini._h.hex(), v["handshake_hash"])

    to_resp, to_ini = ini.split()
    self.assertEqual(res.split(), (to_ini, to_resp))
    for i, (payload, ct) in enumerate(NOISE_MESSAGES[2:], start=2):
      key = to_resp if i % 2 == 0 else to_ini
      nonce = bytes(4) + (i // 2 - 1).to_bytes(8, "little")
      self.assertEqual(ChaCha20Poly1305(key).encrypt(nonce, bytes.fromhex(payload), b"").hex(), ct)

  def test_wrong_key_or_tamper_rejected(self):
    si, sr, other = (X25519PrivateKey.generate() for _ in range(3))
    msg = noise.KKHandshake(True, si, pub(sr)).write(b"\x01")
    with self.assertRaises(noise.NoiseError):
      noise.KKHandshake(False, other, pub(si)).read(msg)
    with self.assertRaises(noise.NoiseError):
      noise.KKHandshake(False, sr, pub(other)).read(msg)
    with self.assertRaises(noise.NoiseError):
      noise.KKHandshake(False, sr, pub(si)).read(msg[:-1] + bytes([msg[-1] ^ 1]))


class TestLink(unittest.TestCase):
  def test_framing(self):
    msg = bytes(range(40))
    frames = link.frames(msg, LINK, 20)
    self.assertEqual([len(f) for f in frames], [20, 20, 9])
    r = link.Reassembler(LINK)
    self.assertEqual([r.feed(f) for f in frames], [None, None, msg])

    for bad in (b"\x02" + LINK.to_bytes(2, "big") + b"x", b"\x00" + (LINK + 1).to_bytes(2, "big") + b"x", b"\x01\x00"):
      with self.assertRaises(link.LinkError):
        r.feed(bad)
    with self.assertRaises(link.LinkError):
      for f in link.frames(bytes(1025), LINK, 244):
        r.feed(f)

  def test_records_reject_replay_and_tamper(self):
    k_a, k_b = bytes([1]) * 32, bytes([2]) * 32
    a, b = link.Records(k_a, k_b, LINK, rekey_interval=4), link.Records(k_b, k_a, LINK, rekey_interval=4)
    recs = [a.seal(bytes([0x30, i])) for i in range(10)]
    with self.assertRaises(link.LinkError):
      b.open(recs[1])
    self.assertEqual([b.open(r) for r in recs], [bytes([0x30, i]) for i in range(10)])
    with self.assertRaises(link.LinkError):
      b.open(recs[-1])
    tampered = a.seal(b"\x30x")
    with self.assertRaises(link.LinkError):
      b.open(tampered[:-1] + bytes([tampered[-1] ^ 1]))

  def test_sign_verify(self):
    for key in (rsa.generate_private_key(public_exponent=65537, key_size=2048), ec.generate_private_key(ec.SECP256R1())):
      alg, sig = link.sign(key, b"data")
      spki = key.public_key().public_bytes(serialization.Encoding.DER, serialization.PublicFormat.SubjectPublicKeyInfo)
      self.assertTrue(link.verify(alg, spki, b"data", sig))
      self.assertFalse(link.verify(alg, spki, b"data!", sig))
      self.assertFalse(link.verify("ES256" if alg == "RS256" else "RS256", spki, b"data", sig))


if __name__ == "__main__":
  unittest.main()
