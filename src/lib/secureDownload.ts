export interface UnlockedDownloads {
  cb2503: string;
  cb2003: string;
}

// AES-256-GCM encrypted download payload (PBKDF2-SHA256, 150,000 iterations).
// Neither the access code nor the destination URLs are stored in plaintext.
const ENCRYPTED_BUNDLE = {
  salt: '4aE03ua4kZlfl4SucRaS9g==',
  iv: 'FTdL7Tok6E3dO/WP',
  data: 'yMeBwY/S1ok0ZsWvEw4IbJsiNHK4s+rGeeJ4BHqa69jLmXS46KI0byWeJREeCiO+Ug/c2vxf6DhU1DEC8xgC9xiYOiaR9JMBJygQH3QPavN3yUNhdXAt+0j3qIuEi/674FWmMfD7CATg+m1KOwEJtx5jAWRX6TwWP1VEAJJmJpsrrm08Mm1D2eBAeNMFiwOPa4Oxg8QKNKTOr8mw1BCW2WVqqFDXuBhrsCxNYDsASVehNqF0mPG88HCD3U8hmfKgxqp2maeiJSOm+LqMVQ==',
  iterations: 150000,
};

function base64ToBytes(b64: string): Uint8Array {
  const bin = atob(b64);
  const bytes = new Uint8Array(bin.length);
  for (let i = 0; i < bin.length; i++) {
    bytes[i] = bin.charCodeAt(i);
  }
  return bytes;
}

export async function unlockDownloadLinks(accessCode: string): Promise<UnlockedDownloads> {
  const trimmed = accessCode.trim();
  if (!trimmed) {
    throw new Error('Please enter an access code.');
  }

  const enc = new TextEncoder();
  const keyMaterial = await crypto.subtle.importKey(
    'raw',
    enc.encode(trimmed),
    { name: 'PBKDF2' },
    false,
    ['deriveKey']
  );

  const salt = base64ToBytes(ENCRYPTED_BUNDLE.salt);
  const iv = base64ToBytes(ENCRYPTED_BUNDLE.iv);
  const ciphertext = base64ToBytes(ENCRYPTED_BUNDLE.data);

  const aesKey = await crypto.subtle.deriveKey(
    {
      name: 'PBKDF2',
      salt: salt.buffer as ArrayBuffer,
      iterations: ENCRYPTED_BUNDLE.iterations,
      hash: 'SHA-256',
    },
    keyMaterial,
    { name: 'AES-GCM', length: 256 },
    false,
    ['decrypt']
  );

  try {
    const plainBuf = await crypto.subtle.decrypt(
      { name: 'AES-GCM', iv: iv.buffer as ArrayBuffer },
      aesKey,
      ciphertext.buffer as ArrayBuffer
    );
    const json = new TextDecoder().decode(plainBuf);
    return JSON.parse(json) as UnlockedDownloads;
  } catch {
    throw new Error('Invalid access code. Please check your code and try again.');
  }
}
